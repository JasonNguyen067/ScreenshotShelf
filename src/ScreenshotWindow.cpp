#include "ScreenshotWindow.hpp"
#include <QLabel>

ScreenshotWindow::ScreenshotWindow(const QImage& image, QWidget* parent) 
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

    auto* label = new QLabel(this);

    const qreal ratio = devicePixelRatioF();
    const int size = qRound(300 * ratio);

    QPixmap pixmap = QPixmap::fromImage(image).scaled(
        size, size, Qt::KeepAspectRatio, Qt::SmoothTransformation);
    pixmap.setDevicePixelRatio(ratio);

    label->setPixmap(pixmap);

    label->adjustSize();
    adjustSize();

}