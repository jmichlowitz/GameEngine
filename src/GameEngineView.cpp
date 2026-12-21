#include "GameEngineView.h"

#include <QDebug>
#include <QFocusEvent>
#include <QKeyEvent>
#include <QOpenGLShaderProgram>
#include <QVector2D>

#include <algorithm>
#include <cstddef>
#include <cmath>

namespace
{
// Interleaved position and RGB data copied to the OpenGL vertex buffer.
struct Vertex
{
    GLfloat x; ///< Horizontal normalized-device coordinate.
    GLfloat y; ///< Vertical normalized-device coordinate.
    GLfloat red; ///< Red color component.
    GLfloat green; ///< Green color component.
    GLfloat blue; ///< Blue color component.
};

// Triangle corners in normalized device coordinates, each with its own color.
constexpr Vertex vertices[] = {
    {0.0F, 0.72F, 0.98F, 0.55F, 0.25F},
    {-0.68F, -0.55F, 0.25F, 0.72F, 0.98F},
    {0.68F, -0.55F, 0.55F, 0.9F, 0.45F},
};
// The shader rotates about the geometric centroid so the triangle spins in place.
constexpr GLfloat triangleCenterX =
    (vertices[0].x + vertices[1].x + vertices[2].x) / 3.0F;
constexpr GLfloat triangleCenterY =
    (vertices[0].y + vertices[1].y + vertices[2].y) / 3.0F;
}

GameEngineView::GameEngineView(QWidget *parent)
    : QOpenGLWidget(parent)
{
    // The view receives arrow keys directly; elapsed time makes rotation
    // independent of timer and rendering frame rates.
    setFocusPolicy(Qt::StrongFocus);
    connect(&m_gameLoopTimer, &QTimer::timeout, this, &GameEngineView::advanceGameLoop);
    m_gameLoopTimer.setTimerType(Qt::PreciseTimer);
    m_elapsedTimer.start();
    m_gameLoopTimer.start(16);
}

GameEngineView::~GameEngineView()
{
    if (context() && context()->isValid()) {
        // OpenGL objects must be destroyed with their owning context current.
        makeCurrent();
        m_program.reset();
        m_vertexBuffer.destroy();
        m_vertexArray.destroy();
        doneCurrent();
    }
}

void GameEngineView::initializeGL()
{
    if (!initializeOpenGLFunctions()) {
        qCritical() << "Failed to initialize OpenGL 3.3 functions.";
        return;
    }

    // The vertex shader rotates positions around a uniform pivot; the fragment
    // shader passes interpolated vertex colors through to the framebuffer.
    m_program = std::make_unique<QOpenGLShaderProgram>();
    const char *vertexShader = R"(
        #version 330 core
        // Attribute locations match the position and RGB fields in Vertex.
        layout (location = 0) in vec2 position;
        layout (location = 1) in vec3 color;
        uniform float rotationAngle;
        uniform vec2 rotationCenter;
        out vec3 vertexColor;

        void main()
        {
            float cosine = cos(rotationAngle);
            float sine = sin(rotationAngle);
            // Translate to the pivot, rotate, then translate back.
            vec2 relativePosition = position - rotationCenter;
            vec2 rotatedPosition = rotationCenter + vec2(
                cosine * relativePosition.x - sine * relativePosition.y,
                sine * relativePosition.x + cosine * relativePosition.y);
            gl_Position = vec4(rotatedPosition, 0.0, 1.0);
            vertexColor = color;
        }
    )";
    const char *fragmentShader = R"(
        #version 330 core
        in vec3 vertexColor;
        out vec4 fragmentColor;

        void main()
        {
            fragmentColor = vec4(vertexColor, 1.0);
        }
    )";

    if (!m_program->addShaderFromSourceCode(QOpenGLShader::Vertex, vertexShader)
        || !m_program->addShaderFromSourceCode(QOpenGLShader::Fragment, fragmentShader)
        || !m_program->link()) {
        qCritical().noquote() << "Failed to set up OpenGL shaders:" << m_program->log();
        m_program.reset();
        return;
    }

    m_rotationUniformLocation = m_program->uniformLocation("rotationAngle");
    m_rotationCenterUniformLocation = m_program->uniformLocation("rotationCenter");
    if (m_rotationUniformLocation < 0 || m_rotationCenterUniformLocation < 0) {
        qCritical() << "Failed to find the triangle rotation shader uniforms.";
        m_program.reset();
        return;
    }

    // The centroid is constant for this mesh, so only the angle changes per frame.
    m_program->bind();
    m_program->setUniformValue(
        m_rotationCenterUniformLocation, QVector2D(triangleCenterX, triangleCenterY));
    m_program->release();

    if (!m_vertexArray.create() || !m_vertexBuffer.create()) {
        qCritical() << "Failed to create OpenGL vertex resources.";
        return;
    }

    m_vertexArray.bind();
    m_vertexBuffer.bind();
    m_vertexBuffer.allocate(vertices, static_cast<int>(sizeof(vertices)));

    // Describe the interleaved vertex layout to the matching shader attributes.
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), nullptr);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(
        1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex),
        reinterpret_cast<const void *>(offsetof(Vertex, red)));

    m_vertexBuffer.release();
    m_vertexArray.release();
    m_initialized = true;
}

void GameEngineView::resizeGL(int width, int height)
{
    // Qt reports logical pixels; glViewport needs physical framebuffer pixels
    // on HiDPI displays.
    const qreal pixelRatio = devicePixelRatioF();
    glViewport(0, 0, qRound(width * pixelRatio), qRound(height * pixelRatio));
}

void GameEngineView::paintGL()
{
    glClearColor(0.08F, 0.1F, 0.14F, 1.0F);
    glClear(GL_COLOR_BUFFER_BIT);

    if (!m_initialized || !m_program) {
        return;
    }

    // Bind the current transform and vertex layout, then draw the three vertices.
    m_program->bind();
    m_program->setUniformValue(m_rotationUniformLocation, m_rotationRadians);
    m_vertexArray.bind();
    glDrawArrays(GL_TRIANGLES, 0, 3);
    m_vertexArray.release();
    m_program->release();
}

void GameEngineView::keyPressEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_Left) {
        // Ignore synthetic auto-repeat transitions; change state only on
        // physical press and release events.
        if (!event->isAutoRepeat()) {
            m_leftPressed = true;
        }
        event->accept();
        return;
    }

    if (event->key() == Qt::Key_Right) {
        if (!event->isAutoRepeat()) {
            m_rightPressed = true;
        }
        event->accept();
        return;
    }

    QOpenGLWidget::keyPressEvent(event);
}

void GameEngineView::keyReleaseEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_Left) {
        if (!event->isAutoRepeat()) {
            m_leftPressed = false;
        }
        event->accept();
        return;
    }

    if (event->key() == Qt::Key_Right) {
        if (!event->isAutoRepeat()) {
            m_rightPressed = false;
        }
        event->accept();
        return;
    }

    QOpenGLWidget::keyReleaseEvent(event);
}

void GameEngineView::focusOutEvent(QFocusEvent *event)
{
    // Prevent stuck rotation if focus changes before a release event arrives.
    m_leftPressed = false;
    m_rightPressed = false;
    QOpenGLWidget::focusOutEvent(event);
}

void GameEngineView::advanceGameLoop()
{
    // Angles are measured in radians; cap a delayed tick to avoid a large jump
    // after the application has been paused or the machine has been busy.
    constexpr float rotationSpeed = 2.5F; // Radians per second.
    constexpr float fullRotation = 6.28318530718F; // 2*pi radians.
    const qint64 elapsedMilliseconds = std::min<qint64>(m_elapsedTimer.restart(), 100);
    const float deltaSeconds = static_cast<float>(elapsedMilliseconds) / 1000.0F;
    // Left is positive (counter-clockwise); right is negative (clockwise).
    // Holding both keys cancels rotation.
    const int direction = static_cast<int>(m_leftPressed) - static_cast<int>(m_rightPressed);

    if (direction == 0) {
        return;
    }

    // Keep the angle bounded so it does not grow without limit during long sessions.
    m_rotationRadians = std::fmod(
        m_rotationRadians + static_cast<float>(direction) * rotationSpeed * deltaSeconds,
        fullRotation);
    if (m_rotationRadians < 0.0F) {
        m_rotationRadians += fullRotation;
    }
    update();
}
