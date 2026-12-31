#include "layout/LayoutEngine.hpp"

QPoint LayoutEngine::positionFor(const QRect& availableArea, const QSize& windowSize, Placement placement, int margin) const {
    const int rightX = availableArea.right() - windowSize.width() - margin + 1;
    const int bottomY = availableArea.bottom() - windowSize.height() - margin + 1;
    const int topY = availableArea.top() + margin;

    switch (placement) {
    case Placement::TopRight:
        return {rightX, topY};

    case Placement::Center: {
        const int x = availableArea.left() + (availableArea.width() - windowSize.width()) / 2;
        const int y = availableArea.top() + (availableArea.height() - windowSize.height()) / 2;
        return {x, y};
    }

    case Placement::BottomRight:
    case Placement::Cursor:  // not supported yet, so behave like BottomRight
    case Placement::Custom:  // not supported yet, so behave like BottomRight
        break;
    }

    return {rightX, bottomY};
}

std::vector<QPoint> LayoutEngine::layoutStack(const QRect& availableArea, const std::vector<QSize>& sizes, const AppConfig& config) const {
    if (sizes.empty()) {
        return {};
    }

    switch (config.stackMode) {
    case StackMode::Disabled:
        return layoutOverlapping(availableArea, sizes, config);
    case StackMode::Vertical:
    case StackMode::Horizontal:  // not supported yet, so behave like Vertical
    case StackMode::Cascade:     // not supported yet, so behave like Vertical
        break;
    }

    return layoutVertical(availableArea, sizes, config);
}

std::vector<QPoint> LayoutEngine::layoutOverlapping(const QRect& availableArea, const std::vector<QSize>& sizes, const AppConfig& config) const {
    std::vector<QPoint> positions;
    positions.reserve(sizes.size());

    for (const QSize& size : sizes) {
        positions.push_back(positionFor(availableArea, size, config.placement, config.margin));
    }

    return positions;
}

std::vector<QPoint> LayoutEngine::layoutVertical(const QRect& availableArea, const std::vector<QSize>& sizes, const AppConfig& config) const {
    std::vector<QPoint> positions;
    positions.reserve(sizes.size());

    // The newest card (sizes[0]) goes exactly where a single card would.
    QPoint current = positionFor(availableArea, sizes[0], config.placement, config.margin);
    positions.push_back(current);

    // Bottom placements stack upward; top and center placements stack downward.
    const bool stackUp = config.placement != Placement::TopRight && config.placement != Placement::Center;

    for (std::size_t i = 1; i < sizes.size(); ++i) {
        const QSize& previous = sizes[i - 1];
        const QSize& size = sizes[i];

        const int x = positionFor(availableArea, size, config.placement, config.margin).x();
        const int y = stackUp ? current.y() - config.stackSpacing - size.height() : current.y() + previous.height() + config.stackSpacing;

        // Stop before a card would leave the usable area.
        const bool offScreen = stackUp ? y < availableArea.top() : y + size.height() - 1 > availableArea.bottom();
        if (offScreen) {
            break;
        }

        current = QPoint(x, y);
        positions.push_back(current);
    }

    return positions;
}
