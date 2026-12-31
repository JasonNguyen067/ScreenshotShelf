#include "ui/ScreenshotWindow.hpp"
#include "macos/FileDrag.hpp"
#include "macos/NativeWindow.hpp"
#include <QApplication>
#include <QLabel>
#include <QMouseEvent>
#include <QPointer>
#include <QPushButton>
#include <QTimer>
#include <QDebug>
#include <QCursor>

#include <algorithm>

ScreenshotWindow::ScreenshotWindow(const QString& path, const QImage& image, const AppConfig& config, QWidget* parent)
    : QWidget(parent)
    , path_(path)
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

    pixmap_ = pixmap;
    label->setPixmap(pixmap);
    label->adjustSize();
    adjustSize();
}

void ScreenshotWindow::startLifetimeTimer(std::chrono::milliseconds lifetime) {
    lifetimeTimer_.setSingleShot(true);
    lifetime_ = lifetime;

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

bool ScreenshotWindow::isDragging() const {
    return state_ == ScreenshotState::Dragging;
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
    if (lifetime_.count() > 0) {
        lifetimeTimer_.start(lifetime_);
    }
}

// Remember where the mouse went down, to tell a drag from a click.
void ScreenshotWindow::mousePressEvent(QMouseEvent* event) {
    pressPosition_ = event->pos();
}

// Qt calls this while the mouse moves with a button held down.
void ScreenshotWindow::mouseMoveEvent(QMouseEvent* event) {
    const QPoint moved = event->pos() - pressPosition_;
    if (moved.manhattanLength() < QApplication::startDragDistance()) {
        return;
    }

    startDrag();
}

void ScreenshotWindow::startDrag() {
    const ScreenshotState before = state_;
    const std::chrono::milliseconds remaining = lifetimeTimer_.remainingTimeAsDuration();

    if (!transitionTo(ScreenshotState::Dragging)) {
        return;
    }
    lifetimeTimer_.stop();

    // This waits here until the mouse is released, while the app keeps running.
    const QPointer<ScreenshotWindow> self(this);
    const bool accepted = macos::dragFile(*this, path_, pixmap_);
    if (self == nullptr) {
        return;
    }

    finishDrag(accepted, before, remaining);
}

void ScreenshotWindow::finishDrag(bool accepted, ScreenshotState before, std::chrono::milliseconds remaining) {
    if (accepted) {
        dismiss();
        return;
    }

    // Missed: go back to being visible or pinned.
    transitionTo(before);

    // A visible card carries on with the time it had left, but at least 3 seconds.
    if (before == ScreenshotState::Visible && lifetime_.count() > 0) {
        lifetimeTimer_.start(std::max(remaining, std::chrono::milliseconds{3000}));
    }
}
