#pragma once

#include <QOpenGLBuffer>
#include <QOpenGLFunctions_3_3_Core>
#include <QOpenGLVertexArrayObject>
#include <QOpenGLWidget>
#include <QElapsedTimer>
#include <QTimer>

#include <memory>

class QFocusEvent;
class QKeyEvent;
class QOpenGLShaderProgram;

class GameEngineView final : public QOpenGLWidget, protected QOpenGLFunctions_3_3_Core
{
public:
    explicit GameEngineView(QWidget *parent = nullptr);
    ~GameEngineView() override;

protected:
    void initializeGL() override;
    void resizeGL(int width, int height) override;
    void paintGL() override;
    void keyPressEvent(QKeyEvent *event) override;
    void keyReleaseEvent(QKeyEvent *event) override;
    void focusOutEvent(QFocusEvent *event) override;

private:
    void advanceGameLoop();

    bool m_initialized = false;
    bool m_leftPressed = false;
    bool m_rightPressed = false;
    float m_rotationRadians = 0.0F;
    int m_rotationUniformLocation = -1;
    int m_rotationCenterUniformLocation = -1;
    QOpenGLVertexArrayObject m_vertexArray;
    QOpenGLBuffer m_vertexBuffer{QOpenGLBuffer::VertexBuffer};
    std::unique_ptr<QOpenGLShaderProgram> m_program;
    QElapsedTimer m_elapsedTimer;
    QTimer m_gameLoopTimer;
};
