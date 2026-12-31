#include "watcher/ScreenshotWatcher.hpp"
#include <QDir>
#include <QFile>
#include <sys/xattr.h>

namespace {

bool isScreenCapture(const QString& path) {
    QByteArray bytes = QFile::encodeName(path);
    const char* raw = bytes.constData();

    bool isScreenshot = getxattr(raw, "com.apple.metadata:kMDItemIsScreenCapture", nullptr, 0, 0, 0) >= 0;


    return isScreenshot;
}

}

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

        if (!isScreenCapture(dir.filePath(name))) continue;

        emit screenshotFound(dir.filePath(name));
    }
}

