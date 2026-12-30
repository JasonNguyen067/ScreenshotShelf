#pragma once

#include <QObject>
#include <QString>

#include "config/AppConfig.hpp"

class ScreenshotManager final : public QObject {
    Q_OBJECT

public:
    explicit ScreenshotManager(const AppConfig& config, QObject* parent = nullptr);

public slots:
    void onScreenshotFound(const QString& path);

private:
    void tryLoad(const QString& path, int attempt);

    const AppConfig& config_;
};
