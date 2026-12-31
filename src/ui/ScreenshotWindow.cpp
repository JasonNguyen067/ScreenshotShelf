#include "ui/ScreenshotWindow.hpp"
#include <QGuiApplication>
#include <QScreen>
#include <QLabel>
#include <QTimer>
#include <QDebug>

#include "layout/LayoutEngine.hpp"

ScreenshotWindow::ScreenshotWindow(const QImage& image, const AppConfig& config, QWidget* parent) 
    : QWidget(parent)
{
    setWindowFlags(
        Qt::Tool |
        Qt::FramelessWindowHint |
        Qt::WindowStaysOnTopHint |
        Qt::WindowDoesNotAcceptFocus
    );

    setAttribute(Qt::WA_ShowWithoutActivating);
    setAttribute(Qt::WA_MacAlwaysShowToolWindow);
    setAttribute(Qt::WA_DeleteOnClose);

    auto* label = new QLabel(this);

    const qreal ratio = devicePixelRatioF();
    const int pixels = qRound(config.cardSize * ratio);

    QPixmap pixmap = QPixmap::fromImage(image).scaled(
        pixels, pixels, Qt::KeepAspectRatio, Qt::SmoothTransformation);
    pixmap.setDevicePixelRatio(ratio);

    label->setPixmap(pixmap);
    QTimer::singleShot(config.lifetime, this, &QWidget::close);

    label->adjustSize();
    adjustSize();

    QScreen* screen = QGuiApplication::primaryScreen();
    if (screen == nullptr) {
        return;
    }

    const QRect area = screen->availableGeometry();
    move(LayoutEngine{}.positionFor(area, size(), config.placement, config.margin));

}

ScreenshotWindow::~ScreenshotWindow() {
    qDebug() << "window destroyed";
}

