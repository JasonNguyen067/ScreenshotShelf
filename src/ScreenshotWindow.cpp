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

    label->setPixmap(QPixmap::fromImage(image).scaled(300, 300, Qt::KeepAspectRatio, Qt::SmoothTransformation));
}