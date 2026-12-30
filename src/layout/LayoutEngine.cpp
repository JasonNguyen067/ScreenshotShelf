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
