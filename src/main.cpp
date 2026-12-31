#include <QApplication>
#include <QStandardPaths>
#include "watcher/ScreenshotWatcher.hpp"
#include "config/AppConfig.hpp"
#include "config/ConfigStore.hpp"
#include "manager/ScreenshotManager.hpp"
#include "ui/SettingsWindow.hpp"

int main(int argc, char* argv[]) {

    QApplication app(argc, argv);


    QApplication::setOrganizationName("YourName");
    QApplication::setApplicationName("ScreenshotShelf");

    const QString screenshotFolder = 
        QStandardPaths::writableLocation(QStandardPaths::DesktopLocation);

    const ConfigStore store;
    AppConfig config = store.load();

    ScreenshotWatcher watcher(screenshotFolder);
    ScreenshotManager manager(config);

    QObject::connect(&watcher, &ScreenshotWatcher::screenshotFound,
                     &manager, &ScreenshotManager::onScreenshotFound);

    SettingsWindow settings(config, store);
    settings.show();

    return app.exec();
}