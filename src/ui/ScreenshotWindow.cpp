#include "ui/ScreenshotWindow.hpp"
#include "macos/NativeWindow.hpp"
#include <QLabel>
#include <QPushButton>
#include <QTimer>
#include <QDebug>
#include <QCursor>

ScreenshotWindow::ScreenshotWindow(const QImage& image, const AppConfig& config, QWidget* parent)
    : QWidget(parent)
{
    configureWindow();
    showImage(image, config.cardSize);
    addButtons();
    startLifetimeTimer(config.lifetime);
}

ScreenshotWindow::~ScreenshotWindow() {
    qDebug() << "window destroyed";
}

void ScreenshotWindow::configureWindow() {
    setWindowFlags(
        Qt::Tool |
        Qt::FramelessWindowHint |
        Qt::WindowStaysOnTopHint |
        Qt::WindowDoesNotAcceptFocus
    );

    setAttribute(Qt::WA_ShowWithoutActivating);
    setAttribute(Qt::WA_MacAlwaysShowToolWindow);
    setAttribute(Qt::WA_DeleteOnClose);

    macos::makeNonActivating(*this);
}

void ScreenshotWindow::showImage(const QImage& image, int cardSize) {
    auto* label = new QLabel(this);

    const qreal ratio = devicePixelRatioF();
    const int pixels = qRound(cardSize * ratio);

    QPixmap pixmap = QPixmap::fromImage(image).scaled(
        pixels, pixels, Qt::KeepAspectRatio, Qt::SmoothTransformation);
    pixmap.setDevicePixelRatio(ratio);

    label->setPixmap(pixmap);
    label->adjustSize();
    adjustSize();
}

void ScreenshotWindow::startLifetimeTimer(std::chrono::milliseconds lifetime) {
    lifetimeTimer_.setSingleShot(true);
    lifetimeTimer_.setInterval(lifetime);

    connect(&lifetimeTimer_, &QTimer::timeout, this, [this] {
        if (state_ == ScreenshotState::Visible) {
            dismiss();
        }
    });

    startCountdown();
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

void ScreenshotWindow::pin() {
    if (transitionTo(ScreenshotState::Pinned)) {
        lifetimeTimer_.stop();
        emit pinChanged();
    }
}

void ScreenshotWindow::unpin() {
    if (transitionTo(ScreenshotState::Visible)) {
        startCountdown();
        emit pinChanged();
    }
}

bool ScreenshotWindow::isPinned() const {
    return state_ == ScreenshotState::Pinned;
}

void ScreenshotWindow::addButtons() {
    const int size = 24;
    const int gap = 6;
    const QString style = "background: rgba(0, 0, 0, 160); color: white; border-radius: 12px;";

    closeButton_ = new QPushButton("✕", this);
    closeButton_->hide();
    closeButton_->setFixedSize(size, size);
    closeButton_->move(width() - size - gap, gap);
    closeButton_->setStyleSheet(style);

    pinButton_ = new QPushButton("📌", this);
    pinButton_->hide();
    pinButton_->setFixedSize(size, size);
    pinButton_->move(closeButton_->x() - size - gap, gap);
    pinButton_->setStyleSheet(style);

    connect(closeButton_, &QPushButton::clicked, this, [this] {
        dismiss();
    });

    connect(pinButton_, &QPushButton::clicked, this, [this] {
        if (isPinned()) {
            unpin();
        } else {
            pin();
        }
    });

    connect(&hoverTimer_, &QTimer::timeout, this, &ScreenshotWindow::updateHover);
    hoverTimer_.start(100);
}

// macOS only sends enterEvent and leaveEvent to the active app, and another app is
// usually active when a card appears. So check the mouse position ourselves.
void ScreenshotWindow::updateHover() {
    const bool hovering = frameGeometry().contains(QCursor::pos());
    closeButton_->setVisible(hovering);
    pinButton_->setVisible(hovering || isPinned());
}

// A lifetime of 0 means never. A QTimer set to 0 would go off straight away.
void ScreenshotWindow::startCountdown() {
    if (lifetimeTimer_.interval() > 0) {
        lifetimeTimer_.start();
    }
}
