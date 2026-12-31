#pragma once
#include <QString>
#include <QDateTime>

enum class ScreenshotState {
    Appearing,
    Visible,
    Pinned,
    Dragging,
    Dismissing
};

constexpr const char* stateName(ScreenshotState s) {
    switch(s) {
        case ScreenshotState::Appearing: return "Appearing";
        case ScreenshotState::Visible: return "Visible";
        case ScreenshotState::Pinned: return "Pinned";
        case ScreenshotState::Dragging: return "Dragging";
        case ScreenshotState::Dismissing: return "Dismissing";
    }

    return "Unknown";
}

struct Screenshot {
    QString path;
    QDateTime discoveredAt;
    ScreenshotState state {ScreenshotState::Appearing};
};


constexpr bool canTransition(ScreenshotState from, ScreenshotState to) {
    switch (from) {
    case ScreenshotState::Appearing:
        return to == ScreenshotState::Visible || to == ScreenshotState::Dismissing;
    case ScreenshotState::Visible:
        return to == ScreenshotState::Pinned || to == ScreenshotState::Dragging || to == ScreenshotState::Dismissing;
    case ScreenshotState::Pinned:
        return to == ScreenshotState::Visible || to == ScreenshotState::Dragging || to == ScreenshotState::Dismissing;
    case ScreenshotState::Dismissing:
        return false;
    case ScreenshotState::Dragging:
        return to == ScreenshotState::Visible || to == ScreenshotState::Pinned || to == ScreenshotState::Dismissing;
    }

    return false;
}
