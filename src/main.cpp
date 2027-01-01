#include <QApplication>
#include <QIcon>
#include <QMenu>
#include <QStandardPaths>
#include <QSystemTrayIcon>
#include "watcher/ScreenshotWatcher.hpp"
#include "config/AppConfig.hpp"
#include "config/ConfigStore.hpp"
#include "manager/ScreenshotManager.hpp"
#include "ui/SettingsWindow.hpp"

int main(int argc, char* argv[]) {

    QApplication app(argc, argv);


    QApplication::setOrganizationName("YourName");
    QApplication::setApplicationName("ScreenshotShelf");

    // The app lives in the menu bar, so closing the settings window must not quit it.
    QApplication::setQuitOnLastWindowClosed(false);

    const QString screenshotFolder = 
        QStandardPaths::writableLocation(QStandardPaths::DesktopLocation);

    const ConfigStore store;
    AppConfig config = store.load();

    ScreenshotWatcher watcher(screenshotFolder);
    ScreenshotManager manager(config);

    QObject::connect(&watcher, &ScreenshotWatcher::screenshotFound,
                     &manager, &ScreenshotManager::onScreenshotFound);

    SettingsWindow settings(config, store);

    QMenu menu;
    menu.addAction("Clear All Cards", &manager, &ScreenshotManager::clearAll);

    QAction* pause = menu.addAction("Pause");
    pause->setCheckable(true);
    pause->setChecked(config.paused);
    QObject::connect(pause, &QAction::toggled, &settings, [&config, &store](bool paused) {
        config.paused = paused;
        store.save(config);
    });

    menu.addSeparator();
    menu.addAction("Settings…", &settings, [&settings] {
        settings.show();
        settings.raise();
        settings.activateWindow();
    });
    menu.addAction("Quit", &app, &QApplication::quit);

    QIcon icon = QIcon::fromTheme(QIcon::ThemeIcon::CameraPhoto);
    icon.setIsMask(true);  // lets macOS draw it black or white to match the menu bar

    QSystemTrayIcon tray(icon);
    tray.setToolTip("ScreenshotShelf");
    tray.setContextMenu(&menu);
    tray.show();

    return app.exec();
}
