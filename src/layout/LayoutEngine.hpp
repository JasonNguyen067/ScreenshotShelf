#pragma once

#include <QPoint>
#include <QRect>
#include <QSize>

#include "config/AppConfig.hpp"

class LayoutEngine {
public:
    [[nodiscard]] QPoint positionFor(const QRect& availableArea, const QSize& windowSize, Placement placement, int margin) const;
};
