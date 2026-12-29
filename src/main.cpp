#include "Screenshot.hpp"
#include <QApplication>
#include <QLabel>
#include <QDebug>
#include <QStandardPaths>
#include "ScreenshotWatcher.hpp"
#include <QImage>
#include <QTimer>
#include "ScreenshotWindow.hpp"
#include "config/AppConfig.hpp"
#include "config/ConfigStore.hpp"

constexpr int kMaxLoadAttempts = 5;
constexpr auto kRetryDelay = std::chrono::milliseconds{50};

void tryLoad(const QString& path, int attempt, const AppConfig& config) {
    QImage image(path);

    if (!image.isNull()) {
        qDebug() << "loaded:" << image.size() << "on attempt" << attempt;
        auto* window = new ScreenshotWindow(image, config);
        window->show();

        return;
    }

    qDebug() << "failed to load:" << path << "attempt" << attempt;

    if (attempt >= kMaxLoadAttempts) {
        qWarning() << "giving up on" << path << "after" << attempt << "attempts";
        return;
    }

    QTimer::singleShot(kRetryDelay, [path, attempt, &config] {
        tryLoad(path, attempt + 1, config);
    });
}

int main(int argc, char* argv[]) {

    QApplication app(argc, argv);


    QApplication::setOrganizationName("YourName");
    QApplication::setApplicationName("ScreenshotShelf");

    const QString screenshotFolder = 
        QStandardPaths::writableLocation(QStandardPaths::DesktopLocation);

    const ConfigStore store;
    AppConfig config = store.load();

    ScreenshotWatcher watcher(screenshotFolder);

    QObject::connect(&watcher, &ScreenshotWatcher::screenshotFound, 
                [&config](const QString& path) {
                    qDebug() << "new screenshot:" << path;
                    tryLoad(path, 1, config);
                });

    QLabel label("ScreenshotShelf is running");
    label.resize(320, 100);
    label.show();

    Screenshot object{"hello/path", QDateTime::currentDateTime(), ScreenshotState::Appearing };

    qDebug() << "path: " << object.path << "state: " << stateName(object.state);
    qDebug() << "Folder" << screenshotFolder;

    return app.exec();
}