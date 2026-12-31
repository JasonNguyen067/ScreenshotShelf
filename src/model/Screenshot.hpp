#pragma once
#include <QString>
#include <QDateTime>

enum class ScreenshotState {
    Appearing,
    Visible,
    Pinned,
    Dismissing
};

constexpr const char* stateName(ScreenshotState s) {
    switch(s) {
        case ScreenshotState::Appearing: return "Appearing";
        case ScreenshotState::Visible: return "Visible";
        case ScreenshotState::Pinned: return "Pinned";
        case ScreenshotState::Dismissing: return "Dismissing";
    }

    return "Unknown";
}

struct Screenshot {
    QString path;
    QDateTime discoveredAt;
    ScreenshotState state {ScreenshotState::Appearing};
};

