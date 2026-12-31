#pragma once

#include <QPoint>
#include <QRect>
#include <QSize>

#include <vector>

#include "config/AppConfig.hpp"

class LayoutEngine {
public:
    [[nodiscard]] QPoint positionFor(const QRect& availableArea, const QSize& windowSize, Placement placement, int margin) const;
    [[nodiscard]] std::vector<QPoint> layoutStack(const QRect& availableArea, const std::vector<QSize>& sizes, const AppConfig& config) const;

private:
    [[nodiscard]] std::vector<QPoint> layoutOverlapping(const QRect& availableArea, const std::vector<QSize>& sizes, const AppConfig& config) const;
    [[nodiscard]] std::vector<QPoint> layoutVertical(const QRect& availableArea, const std::vector<QSize>& sizes, const AppConfig& config) const;
};
