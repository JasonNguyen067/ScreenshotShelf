#include "Screenshot.hpp"
#include <QApplication>
#include <QLabel>
#include <QDebug>
#include <QStandardPaths>
#include "ScreenshotWatcher.hpp"
#include <QImage>

int main(int argc, char* argv[]) {

    QApplication app(argc, argv);


    QApplication::setOrganizationName("YourName");
    QApplication::setApplicationName("ScreenshotShelf");

    const QString screenshotFolder = 
        QStandardPaths::writableLocation(QStandardPaths::DesktopLocation);

    ScreenshotWatcher watcher(screenshotFolder);

    QObject::connect(&watcher, &ScreenshotWatcher::screenshotFound, 
                [](const QString& path) {
                    qDebug() << "new screenshot:" << path;

                    QImage image(path);

                    if (image.isNull()) {
                        qDebug() << "failed to load:" << path;
                        return;
                    }

                    qDebug() << "loaded:" << image.size();
                });

    QLabel label("ScreenshotShelf is running");
    label.resize(320, 100);
    label.show();

    Screenshot object{"hello/path", QDateTime::currentDateTime(), ScreenshotState::Appearing };

    qDebug() << "path: " << object.path << "state: " << stateName(object.state);
    qDebug() << "Folder" << screenshotFolder;

    return app.exec();
}