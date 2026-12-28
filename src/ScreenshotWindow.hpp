#pragma once

#include <QImage>
#include <QWidget>

class ScreenshotWindow final : public QWidget {
public:
    explicit ScreenshotWindow(
        const QImage& image,
        QWidget* parent = nullptr
    );
    ~ScreenshotWindow() override;
};