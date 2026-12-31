#include "manager/ScreenshotManager.hpp"

#include <QDebug>
#include <QGuiApplication>
#include <QImage>
#include <QScreen>
#include <QTimer>

#include "layout/LayoutEngine.hpp"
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
    tryLoad(path, 1);
}

void ScreenshotManager::tryLoad(const QString& path, int attempt) {
    QImage image(path);

    if (!image.isNull()) {
        qDebug() << "loaded:" << image.size() << "on attempt" << attempt;
        auto* window = new ScreenshotWindow(image, config_);

        cards_.push_back(window);
        connect(window, &QObject::destroyed, this, [this, window] {
            std::erase(cards_, window);
            relayout();
        });

        while (cards_.size() > config_.maxVisible) {
            closeOldest();
        }

        relayout();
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
    const QScreen* screen = QGuiApplication::primaryScreen();
    if (screen == nullptr) {
        return;
    }

    // cards_ is oldest first, but layoutStack wants newest first, so go backwards.
    std::vector<QSize> sizes;
    for (auto it = cards_.rbegin(); it != cards_.rend(); ++it) {
        sizes.push_back((*it)->size());
    }

    const auto positions = LayoutEngine{}.layoutStack(screen->availableGeometry(), sizes, config_);

    // Not enough room on this screen, so close the oldest cards.
    while (cards_.size() > positions.size()) {
        closeOldest();
    }

    for (std::size_t i = 0; i < positions.size(); ++i) {
        const std::size_t index = cards_.size() - 1 - i;
        ScreenshotWindow* card = cards_[index];
        card->move(positions[i]);
    }
}

void ScreenshotManager::closeOldest() {
    // dismiss() only schedules the deletion, so take the card off the list here.
    ScreenshotWindow* oldest = cards_.front();
    cards_.erase(cards_.begin());
    oldest->dismiss();
}
