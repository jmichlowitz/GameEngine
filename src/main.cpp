#include "GameEngineView.h"

#include <QApplication>
#include <QSurfaceFormat>

/**
 * @brief Configures the OpenGL context and starts the Qt event loop.
 * @param argc Number of command-line arguments.
 * @param argv Command-line arguments passed to the application.
 * @return The exit code returned by Qt's event loop.
 */
int main(int argc, char *argv[])
{
    // Request the OpenGL version and profile used by the GLSL 3.30 shaders.
    // Set this before constructing QApplication or any OpenGL widget.
    QSurfaceFormat format;
    format.setRenderableType(QSurfaceFormat::OpenGL);
    format.setVersion(3, 3);
    format.setProfile(QSurfaceFormat::CoreProfile);
    QSurfaceFormat::setDefaultFormat(format);

    QApplication app(argc, argv);

    // Create the main render view; QApplication owns the event loop and dispatches input.
    GameEngineView view;
    view.setWindowTitle("Game Engine - OpenGL");
    view.resize(960, 540);
    view.show();

    return app.exec();
}
