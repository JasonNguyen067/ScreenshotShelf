#include "ui/MessageWindow.hpp"
#include "macos/NativeWindow.hpp"

#include <QGuiApplication>
#include <QLabel>
#include <QScreen>
#include <QTimer>

#include <chrono>

MessageWindow::MessageWindow(const QString& text, QWidget* parent)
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
    setAttribute(Qt::WA_TranslucentBackground);
    setAttribute(Qt::WA_DeleteOnClose);

    macos::makeNonActivating(*this);
    macos::showOnAllDesktops(*this);

    auto* label = new QLabel(text, this);
    label->setAlignment(Qt::AlignCenter);
    label->setStyleSheet("background: rgba(0, 0, 0, 200); color: white; border-radius: 14px; padding: 18px 26px; font-size: 15px;");
    label->adjustSize();
    adjustSize();

    const QScreen* screen = QGuiApplication::primaryScreen();
    if (screen != nullptr) {
        move(screen->availableGeometry().center() - rect().center());
    }

    QTimer::singleShot(std::chrono::seconds{3}, this, &QWidget::close);
}
