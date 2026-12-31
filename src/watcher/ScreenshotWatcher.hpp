#pragma once

#include <QFileSystemWatcher>
#include <QObject>
#include <QSet>
#include <QString>

class ScreenshotWatcher final : public QObject {
    Q_OBJECT

public:
    explicit ScreenshotWatcher(
        QString folder,
        QObject* parent = nullptr
    );

signals:
    void screenshotFound(const QString& path);

private slots:
    void rescan();

private:
    QString folder_;
    QFileSystemWatcher watcher_;
    QSet<QString> knownFiles_;
};
