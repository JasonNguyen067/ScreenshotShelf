#include "manager/ScreenshotManager.hpp"

#include <QDebug>
#include <QGuiApplication>
#include <QImage>
#include <QScreen>
#include <QTimer>

#include <algorithm>

#include "animation/AnimationEngine.hpp"
#include "layout/LayoutEngine.hpp"
#include "ui/MessageWindow.hpp"
#include "ui/ScreenshotWindow.hpp"

namespace {

constexpr int kMaxLoadAttempts = 5;
constexpr auto kRetryDelay = std::chrono::milliseconds{50};

} // namespace

ScreenshotManager::ScreenshotManager(const AppConfig& config, QObject* parent)
    : QObject(parent)
    , config_(config)
{
}

void ScreenshotManager::onScreenshotFound(const QString& path) {
    qDebug() << "new screenshot:" << path;
    if (config_.paused) {
        return;
    }
    tryLoad(path, 1);
}

void ScreenshotManager::tryLoad(const QString& path, int attempt) {
    QImage image(path);

    if (!image.isNull()) {
        qDebug() << "loaded:" << image.size() << "on attempt" << attempt;
        auto* window = new ScreenshotWindow(path, image, config_);

        cards_.push_back(window);
        connect(window, &QObject::destroyed, this, [this, window] {
            std::erase(cards_, window);
            relayout();
        });
        connect(window, &ScreenshotWindow::pinChanged, this, &ScreenshotManager::relayout);

        while (cards_.size() > config_.maxVisible && closeOldestUnpinned()) {
        }

        relayout();

        // The new card is the one that gets closed when all the others are pinned.
        if (std::find(cards_.begin(), cards_.end(), window) == cards_.end()) {
            showNoRoomMessage();
            return;
        }

        window->show();
        return;
    }

    qDebug() << "failed to load:" << path << "attempt" << attempt;

    if (attempt >= kMaxLoadAttempts) {
        qWarning() << "giving up on" << path << "after" << attempt << "attempts";
        return;
    }

    QTimer::singleShot(kRetryDelay, this, [this, path, attempt] {
        tryLoad(path, attempt + 1);
    });
}

void ScreenshotManager::relayout() {
    std::vector<ScreenshotWindow*> order = cardsFromCorner();
    std::vector<QPoint> positions = stackPositions(order);

    // Not enough room on this screen, so close cards until the rest fit.
    while (positions.size() < order.size() && closeOldestUnpinned()) {
        order = cardsFromCorner();
        positions = stackPositions(order);
    }

    for (std::size_t i = 0; i < positions.size(); ++i) {
        // A new card isn't on screen yet, so there's nowhere to slide from.
        if (order[i]->isVisible()) {
            AnimationEngine{}.slideTo(order[i], positions[i]);
        } else {
            order[i]->move(positions[i]);
        }
    }
}

// The order cards sit in on screen, starting at the corner: pinned cards first, so
// they stay still, then the rest with the newest first.
std::vector<ScreenshotWindow*> ScreenshotManager::cardsFromCorner() const {
    std::vector<ScreenshotWindow*> order;

    for (ScreenshotWindow* card : cards_) {
        if (card->isPinned()) {
            order.push_back(card);
        }
    }

    for (auto it = cards_.rbegin(); it != cards_.rend(); ++it) {
        ScreenshotWindow* card = *it;
        if (!card->isPinned()) {
            order.push_back(card);
        }
    }

    return order;
}

std::vector<QPoint> ScreenshotManager::stackPositions(const std::vector<ScreenshotWindow*>& order) const {
    const QScreen* screen = QGuiApplication::primaryScreen();
    if (screen == nullptr) {
        return {};
    }

    std::vector<QSize> sizes;
    for (const ScreenshotWindow* card : order) {
        sizes.push_back(card->size());
    }

    return LayoutEngine{}.layoutStack(screen->availableGeometry(), sizes, config_);
}

// Returns false if there was nothing to close. Skips pinned cards and one being dragged.
bool ScreenshotManager::closeOldestUnpinned() {
    for (std::size_t i = 0; i < cards_.size(); ++i) {
        ScreenshotWindow* card = cards_[i];
        if (!card->isPinned() && !card->isDragging()) {
            // dismiss() only schedules the deletion, so take the card off the list here.
            std::erase(cards_, card);
            card->dismiss();
            return true;
        }
    }
    return false;
}

void ScreenshotManager::showNoRoomMessage() {
    if (message_ != nullptr) {
        return;
    }

    message_ = new MessageWindow("No room for another card.\nYour screenshot was saved. Unpin a card to make space.");
    message_->show();
}

void ScreenshotManager::clearAll() {
    // Go through a copy, because closing a card changes cards_.
    const std::vector<ScreenshotWindow*> cards = cards_;

    for (ScreenshotWindow* card : cards) {
        if (card->isPinned() && !config_.clearPinned) {
            continue;
        }

        std::erase(cards_, card);
        card->dismiss();
    }
}
