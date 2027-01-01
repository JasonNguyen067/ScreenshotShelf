#pragma once

class QPoint;
class QWidget;

// Decides how a window gets to its place. LayoutEngine decides where that is.
class AnimationEngine {
public:
    void slideTo(QWidget* window, const QPoint& target) const;
};
