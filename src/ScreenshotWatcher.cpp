#include "ScreenshotWatcher.hpp"

ScreenshotWatcher::ScreenshotWatcher(QString folder, QObject* parent) 
    : QObject(parent)
    , folder_(std::move(folder))
{}

void ScreenshotWatcher::rescan() {
    QDir dir(folder_);
    const QStringList files = dir.entryList(QDir::files);

    for (const QString& name : files) {
        if (knownFiles_.contains(name)) {
            continue;
        }

        knownFiles_.insert(name);

        
    }
}

