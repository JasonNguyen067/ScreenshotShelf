#include "ui/ScreenshotWindow.hpp"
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
    const int pixels = qRound(config.cardSize * ratio);

    QPixmap pixmap = QPixmap::fromImage(image).scaled(
        pixels, pixels, Qt::KeepAspectRatio, Qt::SmoothTransformation);
    pixmap.setDevicePixelRatio(ratio);

    label->setPixmap(pixmap);
    QTimer::singleShot(config.lifetime, this, [this] {
        if (state_ == ScreenshotState::Visible) {
            dismiss();
        }
    });

    label->adjustSize();
    adjustSize();
}

ScreenshotWindow::~ScreenshotWindow() {
    qDebug() << "window destroyed";
}

// The only place state_ changes. Checks the rules first.
bool ScreenshotWindow::transitionTo(ScreenshotState next) {
    if (!canTransition(state_, next)) {
        return false;
    }

    qDebug() << "card:" << stateName(state_) << "->" << stateName(next);
    state_ = next;
    return true;
}

// The one way to close a card.
void ScreenshotWindow::dismiss() {
    if (transitionTo(ScreenshotState::Dismissing)) {
        close();
    }
}

// Qt calls this when the card appears on screen.
void ScreenshotWindow::showEvent(QShowEvent* event) {
    QWidget::showEvent(event);
    transitionTo(ScreenshotState::Visible);
}
