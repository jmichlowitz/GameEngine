#include "GameEngineView.h"

#include <QApplication>
#include <QSurfaceFormat>

int main(int argc, char *argv[])
{
    QSurfaceFormat format;
    format.setRenderableType(QSurfaceFormat::OpenGL);
    format.setVersion(3, 3);
    format.setProfile(QSurfaceFormat::CoreProfile);
    QSurfaceFormat::setDefaultFormat(format);

    QApplication app(argc, argv);

    GameEngineView view;
    view.setWindowTitle("Game Engine - OpenGL");
    view.resize(960, 540);
    view.show();

    return app.exec();
}
