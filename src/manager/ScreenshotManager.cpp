#include "manager/ScreenshotManager.hpp"

#include <QDebug>
#include <QImage>
#include <QTimer>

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
