#pragma once

#include <QImage>
#include <QWidget>
#include "config/AppConfig.hpp"

class ScreenshotWindow final : public QWidget {
public:
    explicit ScreenshotWindow(
        const QImage& image,
        const AppConfig& config,
        QWidget* parent = nullptr
    );
    ~ScreenshotWindow() override;
};