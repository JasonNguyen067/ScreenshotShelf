#include "animation/AnimationEngine.hpp"

#include <QPoint>
#include <QPropertyAnimation>
#include <QWidget>

void AnimationEngine::slideTo(QWidget* window, const QPoint& target) const {
    // Stop a slide that's still going, or the two would pull the window back and forth.
    for (QPropertyAnimation* running : window->findChildren<QPropertyAnimation*>()) {
        if (running->propertyName() == "pos") {
            running->stop();
        }
    }

    auto* animation = new QPropertyAnimation(window, "pos", window);
    animation->setDuration(250);
    animation->setEndValue(target);
    animation->setEasingCurve(QEasingCurve::OutCubic);
    animation->start(QAbstractAnimation::DeleteWhenStopped);
}
