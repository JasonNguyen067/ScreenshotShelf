#pragma once
#include <QString>
#include <QDateTime>

enum class ScreenshotState {
    Appearing,
    Visible,
    Pinned,
    Dismissing
};

struct Screenshot {
    QString path;
    QDateTime discoveredAt;
    ScreenshotState state{ScreenshotState::Appearing};
};

