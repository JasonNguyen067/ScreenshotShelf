#include "config/ConfigStore.hpp"

#include <QSettings>

namespace {

constexpr const char* kLifetimeMs = "lifetimeMs";
constexpr const char* kPlacement = "placement";
constexpr const char* kStackMode = "stackMode";
constexpr const char* kMaxVisible = "maxVisible";
constexpr const char* kMargin = "margin";
constexpr const char* kStackSpacing = "stackSpacing";
constexpr const char* kCardSize = "cardSize";
constexpr const char* kPaused = "paused";
constexpr const char* kClearPinned = "clearPinned";

}

AppConfig ConfigStore::load() const {
    const AppConfig defaults;
    QSettings settings;
    AppConfig config;

    config.lifetime = std::chrono::milliseconds{
        settings.value(kLifetimeMs, static_cast<qlonglong>(defaults.lifetime.count())).toLongLong()};
    config.placement = placementFromInt(
        settings.value(kPlacement, toInt(defaults.placement)).toInt(), defaults.placement);
    config.stackMode = stackModeFromInt(
        settings.value(kStackMode, toInt(defaults.stackMode)).toInt(), defaults.stackMode);
    config.maxVisible = static_cast<std::size_t>(
        settings.value(kMaxVisible, static_cast<qulonglong>(defaults.maxVisible)).toULongLong());
    config.margin = settings.value(kMargin, defaults.margin).toInt();
    config.stackSpacing = settings.value(kStackSpacing, defaults.stackSpacing).toInt();
    config.cardSize = settings.value(kCardSize, defaults.cardSize).toInt();
    config.paused = settings.value(kPaused, defaults.paused).toBool();
    config.clearPinned = settings.value(kClearPinned, defaults.clearPinned).toBool();

    return config;
}

void ConfigStore::save(const AppConfig& config) const {
    QSettings settings;

    settings.setValue(kLifetimeMs, static_cast<qlonglong>(config.lifetime.count()));
    settings.setValue(kPlacement, toInt(config.placement));
    settings.setValue(kStackMode, toInt(config.stackMode));
    settings.setValue(kMaxVisible, static_cast<qulonglong>(config.maxVisible));
    settings.setValue(kMargin, config.margin);
    settings.setValue(kStackSpacing, config.stackSpacing);
    settings.setValue(kCardSize, config.cardSize);
    settings.setValue(kPaused, config.paused);
    settings.setValue(kClearPinned, config.clearPinned);
}