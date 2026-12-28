#include "ScreenshotWindow.hpp"
#include <QGuiApplication>
#include <QScreen>
#include <QLabel>
#include <QTimer>
#include <QDebug>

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
    const int size = qRound(config.cardSize * ratio);

    QPixmap pixmap = QPixmap::fromImage(image).scaled(
        size, size, Qt::KeepAspectRatio, Qt::SmoothTransformation);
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
    const int margin = config.margin;

    const int x = area.right() - width() - margin + 1;
    const int y = area.bottom() - height() - margin + 1;

    move(x, y);

}

ScreenshotWindow::~ScreenshotWindow() {
    qDebug() << "window destroyed";
}

