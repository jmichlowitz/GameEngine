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
struct Vertex
{
    GLfloat x;
    GLfloat y;
    GLfloat red;
    GLfloat green;
    GLfloat blue;
};

constexpr Vertex vertices[] = {
    {0.0F, 0.72F, 0.98F, 0.55F, 0.25F},
    {-0.68F, -0.55F, 0.25F, 0.72F, 0.98F},
    {0.68F, -0.55F, 0.55F, 0.9F, 0.45F},
};
constexpr GLfloat triangleCenterX =
    (vertices[0].x + vertices[1].x + vertices[2].x) / 3.0F;
constexpr GLfloat triangleCenterY =
    (vertices[0].y + vertices[1].y + vertices[2].y) / 3.0F;
}

GameEngineView::GameEngineView(QWidget *parent)
    : QOpenGLWidget(parent)
{
    setFocusPolicy(Qt::StrongFocus);
    connect(&m_gameLoopTimer, &QTimer::timeout, this, &GameEngineView::advanceGameLoop);
    m_gameLoopTimer.setTimerType(Qt::PreciseTimer);
    m_elapsedTimer.start();
    m_gameLoopTimer.start(16);
}

GameEngineView::~GameEngineView()
{
    if (context() && context()->isValid()) {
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

    m_program = std::make_unique<QOpenGLShaderProgram>();
    const char *vertexShader = R"(
        #version 330 core
        layout (location = 0) in vec2 position;
        layout (location = 1) in vec3 color;
        uniform float rotationAngle;
        uniform vec2 rotationCenter;
        out vec3 vertexColor;

        void main()
        {
            float cosine = cos(rotationAngle);
            float sine = sin(rotationAngle);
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
    m_leftPressed = false;
    m_rightPressed = false;
    QOpenGLWidget::focusOutEvent(event);
}

void GameEngineView::advanceGameLoop()
{
    constexpr float rotationSpeed = 2.5F;
    constexpr float fullRotation = 6.28318530718F;
    const qint64 elapsedMilliseconds = std::min<qint64>(m_elapsedTimer.restart(), 100);
    const float deltaSeconds = static_cast<float>(elapsedMilliseconds) / 1000.0F;
    const int direction = static_cast<int>(m_leftPressed) - static_cast<int>(m_rightPressed);

    if (direction == 0) {
        return;
    }

    m_rotationRadians = std::fmod(
        m_rotationRadians + static_cast<float>(direction) * rotationSpeed * deltaSeconds,
        fullRotation);
    if (m_rotationRadians < 0.0F) {
        m_rotationRadians += fullRotation;
    }
    update();
}
