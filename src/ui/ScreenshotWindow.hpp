#pragma once

#include <QImage>
#include <QWidget>
#include <QTimer>

#include <chrono>

#include "config/AppConfig.hpp"
#include "model/Screenshot.hpp"

class QPushButton;

class ScreenshotWindow final : public QWidget {
    Q_OBJECT

public:
    explicit ScreenshotWindow(
        const QImage& image,
        const AppConfig& config,
        QWidget* parent = nullptr
    );
    ~ScreenshotWindow() override;

    void dismiss();
    void pin();
    void unpin();
    bool isPinned() const;

signals:
    void pinChanged();

protected:
    void showEvent(QShowEvent* event) override;

private:
    void configureWindow();
    void showImage(const QImage& image, int cardSize);
    void addButtons();
    void updateHover();
    void startLifetimeTimer(std::chrono::milliseconds lifetime);
    void startCountdown();
    bool transitionTo(ScreenshotState next);

    ScreenshotState state_{ScreenshotState::Appearing};
    QTimer lifetimeTimer_;
    QTimer hoverTimer_;
    QPushButton* closeButton_{nullptr};
    QPushButton* pinButton_{nullptr};
};
