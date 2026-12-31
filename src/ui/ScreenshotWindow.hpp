#pragma once

#include <QImage>
#include <QWidget>
#include "config/AppConfig.hpp"
#include "model/Screenshot.hpp"

class ScreenshotWindow final : public QWidget {
public:
    explicit ScreenshotWindow(
        const QImage& image,
        const AppConfig& config,
        QWidget* parent = nullptr
    );
    ~ScreenshotWindow() override;

    void dismiss();

protected:
    void showEvent(QShowEvent* event) override;

private:
    bool transitionTo(ScreenshotState next);

    ScreenshotState state_{ScreenshotState::Appearing};
};
