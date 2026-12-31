#pragma once

#include <QString>
#include <QWidget>

// A short message in the middle of the screen that closes by itself.
class MessageWindow final : public QWidget {
public:
    explicit MessageWindow(const QString& text, QWidget* parent = nullptr);
};
