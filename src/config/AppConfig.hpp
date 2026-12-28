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

struct AppConfig {
    std::chrono::milliseconds lifetime{10'000};

    Placement placement{Placement::BottomRight};
    StackMode stackMode{StackMode::Vertical};

    std::size_t maxVisible{5};

    int margin{20};
    int stackSpacing{12};
    int cardSize{300};

    bool paused{false};
};
