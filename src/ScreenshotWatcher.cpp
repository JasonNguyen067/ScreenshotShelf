#include "ScreenshotWatcher.hpp"
#include <QDir>

ScreenshotWatcher::ScreenshotWatcher(QString folder, QObject* parent) 
    : QObject(parent)
    , folder_(std::move(folder))
{
    QDir dir(folder_);
    const QStringList files = dir.entryList(QDir::Files);

    for (const QString& name : files) {
        knownFiles_.insert(name);
    }

    
    watcher_.addPath(folder_);

    connect(&watcher_, &QFileSystemWatcher::directoryChanged, 
        this, &ScreenshotWatcher::rescan);
}

void ScreenshotWatcher::rescan() {
    QDir dir(folder_);
    const QStringList files = dir.entryList(QDir::Files);

    for (const QString& name : files) {
        if (knownFiles_.contains(name)) {
            continue;
        }

        knownFiles_.insert(name);
        emit screenshotFound(dir.filePath(name));
    }
}

