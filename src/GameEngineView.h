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

/**
 * @brief OpenGL widget that renders and interactively rotates a colored triangle.
 *
 * Qt calls the initialize, resize, and paint hooks as the widget's OpenGL
 * context is created and updated. The arrow-key state is sampled by a timer so
 * rotation speed is based on elapsed time rather than the timer's frame rate.
 */
class GameEngineView final : public QOpenGLWidget, protected QOpenGLFunctions_3_3_Core
{
public:
    /**
     * @brief Creates the view and starts its timer-driven game loop.
     * @param parent Optional parent widget.
     */
    explicit GameEngineView(QWidget *parent = nullptr);

    /** @brief Releases OpenGL resources while the widget's context is current. */
    ~GameEngineView() override;

protected:
    /** @brief Compiles shaders and creates the triangle's OpenGL resources. */
    void initializeGL() override;

    /**
     * @brief Updates the viewport after the widget is resized.
     * @param width Widget width in logical pixels.
     * @param height Widget height in logical pixels.
     */
    void resizeGL(int width, int height) override;

    /** @brief Clears the framebuffer and draws the triangle when initialized. */
    void paintGL() override;

    /** @brief Starts rotation when the left or right arrow key is pressed. */
    void keyPressEvent(QKeyEvent *event) override;

    /** @brief Stops rotation when the left or right arrow key is released. */
    void keyReleaseEvent(QKeyEvent *event) override;

    /**
     * @brief Clears held-key state so focus changes cannot leave rotation stuck.
     */
    void focusOutEvent(QFocusEvent *event) override;

private:
    /** @brief Advances rotation while a key is held and requests a repaint. */
    void advanceGameLoop();

    bool m_initialized = false; ///< Shaders and vertex resources are ready.
    bool m_leftPressed = false; ///< Left arrow is held.
    bool m_rightPressed = false; ///< Right arrow is held.
    float m_rotationRadians = 0.0F; ///< Angle in radians, normalized to [0, 2*pi).
    int m_rotationUniformLocation = -1; ///< Shader location for the changing angle.
    int m_rotationCenterUniformLocation = -1; ///< Shader location for the fixed pivot.
    QOpenGLVertexArrayObject m_vertexArray; ///< Captures vertex attribute and buffer state.
    QOpenGLBuffer m_vertexBuffer{QOpenGLBuffer::VertexBuffer}; ///< Interleaved vertex data.
    std::unique_ptr<QOpenGLShaderProgram> m_program; ///< Linked triangle shaders.
    QElapsedTimer m_elapsedTimer; ///< Measures time between game-loop ticks.
    QTimer m_gameLoopTimer; ///< Requests ticks approximately every 16 ms.
};
