#pragma once

#include <QImage>
#include <QPixmap>
#include <QPoint>
#include <QString>
#include <QWidget>
#include <QTimer>

#include <chrono>

#include "config/AppConfig.hpp"
#include "model/Screenshot.hpp"

class QMenu;
class QPushButton;

class ScreenshotWindow final : public QWidget {
    Q_OBJECT

public:
    explicit ScreenshotWindow(
        const QString& path,
        const QImage& image,
        const AppConfig& config,
        QWidget* parent = nullptr
    );
    ~ScreenshotWindow() override;

    void dismiss();
    void pin();
    void unpin();
    bool isPinned() const;
    bool isDragging() const;

signals:
    void pinChanged();

protected:
    void showEvent(QShowEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;

private:
    void configureWindow();
    void showImage(const QImage& image, int cardSize);
    void addButtons();
    void addMenu();
    void showMenu();
    void copyImage();
    void saveAs();
    void moveToTrash();
    void updateHover();
    void startLifetimeTimer(std::chrono::milliseconds lifetime);
    void startCountdown();
    std::chrono::milliseconds pauseCountdown();
    void resumeCountdown(std::chrono::milliseconds remaining);
    void startDrag();
    void finishDrag(bool accepted, ScreenshotState before, std::chrono::milliseconds remaining);
    bool transitionTo(ScreenshotState next);

    ScreenshotState state_{ScreenshotState::Appearing};
    QString path_;
    QPixmap pixmap_;
    QPoint pressPosition_;
    std::chrono::milliseconds lifetime_{0};
    QTimer lifetimeTimer_;
    QTimer hoverTimer_;
    QPushButton* closeButton_{nullptr};
    QPushButton* pinButton_{nullptr};
    QMenu* menu_{nullptr};
};
