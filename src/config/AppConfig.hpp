#pragma once

#include <chrono>
#include <cstddef>

enum class Placement {
    TopRight,
    BottomRight,
    Center,
    Cursor,
    Custom
};

enum class StackMode {
    Vertical,
    Horizontal,
    Cascade,
    Disabled
};

// Conversions for storage and Qt widgets, which only understand plain ints.
// Keep each enum's first and last values in sync with the range checks below.

constexpr int toInt(Placement placement) {
    return static_cast<int>(placement);
}

constexpr int toInt(StackMode stackMode) {
    return static_cast<int>(stackMode);
}

constexpr Placement placementFromInt(int value, Placement fallback) {
    const bool valid = value >= toInt(Placement::TopRight) && value <= toInt(Placement::Custom);
    return valid ? static_cast<Placement>(value) : fallback;
}

constexpr StackMode stackModeFromInt(int value, StackMode fallback) {
    const bool valid = value >= toInt(StackMode::Vertical) && value <= toInt(StackMode::Disabled);
    return valid ? static_cast<StackMode>(value) : fallback;
}

struct AppConfig {
    std::chrono::milliseconds lifetime{10'000};

    Placement placement{Placement::BottomRight};
    StackMode stackMode{StackMode::Vertical};

    std::size_t maxVisible{5};

    int margin{20};
    int stackSpacing{12};
    int cardSize{300};

    bool paused{false};
    bool clearPinned{true};  // whether Clear All also closes pinned cards
};
