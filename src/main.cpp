#include <QApplication>
#include <QDebug>
#include <QIcon>
#include <QMenu>
#include <QStandardPaths>
#include <QSystemTrayIcon>
#include "watcher/ScreenshotWatcher.hpp"
#include "config/AppConfig.hpp"
#include "config/ConfigStore.hpp"
#include "macos/GlobalHotkey.hpp"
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

    // The same keys work while another app is active.
    const macos::GlobalHotkey clearHotkey([&manager] { manager.clearAll(); });
    if (!clearHotkey.isRegistered()) {
        qWarning() << "couldn't set up Control + Option + X";
    }

    SettingsWindow settings(config, store);

    QMenu menu;
    QAction* clear = menu.addAction("Clear All Cards", &manager, &ScreenshotManager::clearAll);
    clear->setShortcut(QKeySequence(Qt::META | Qt::ALT | Qt::Key_X));  // META is Control on a Mac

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
