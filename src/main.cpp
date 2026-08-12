#include "Screenshot.hpp"
#include <QApplication>
#include <QLabel>
#include <QDebug>

int main(int argc, char* argv[])
{
    QApplication app(argc, argv);

    QApplication::setOrganizationName("YourName");
    QApplication::setApplicationName("ScreenshotShelf");

    QLabel label("ScreenshotShelf is running");
    label.resize(320, 100);
    label.show();

    Screenshot object {"hello/path", QDateTime::currentDateTime(), ScreenshotState::Appearing };

    qDebug() << "path: " << object.path << "state: " << stateName(object.state);

    return app.exec();
}