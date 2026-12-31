#pragma once

#include <QObject>
#include <QString>

#include <vector>

#include "config/AppConfig.hpp"

class ScreenshotWindow;

class ScreenshotManager final : public QObject {
    Q_OBJECT

public:
    explicit ScreenshotManager(const AppConfig& config, QObject* parent = nullptr);

public slots:
    void onScreenshotFound(const QString& path);

private:
    void tryLoad(const QString& path, int attempt);
    void relayout();
    void closeOldest();

    const AppConfig& config_;
    std::vector<ScreenshotWindow*> cards_;  // oldest first
};
