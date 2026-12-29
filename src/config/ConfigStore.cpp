#include "ConfigStore.hpp"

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

}

AppConfig ConfigStore::load() const {
    const AppConfig defaults;
    QSettings settings;
    AppConfig config;

    config.lifetime = std::chrono::milliseconds{
        settings.value(kLifetimeMs, static_cast<qlonglong>(defaults.lifetime.count())).toLongLong()};
    const int placement = settings.value(kPlacement, static_cast<int>(defaults.placement)).toInt();
    const bool placementValid = 
        placement >= static_cast<int>(Placement::TopRight) && 
        placement <= static_cast<int>(Placement::Custom);
    config.placement = placementValid ? static_cast<Placement>(placement) : defaults.placement;

    const int stackMode = settings.value(kStackMode, static_cast<int>(defaults.stackMode)).toInt();
    const bool stackModeValid =
        stackMode >= static_cast<int>(StackMode::Vertical) &&
        stackMode <= static_cast<int>(StackMode::Disabled);
    config.stackMode = stackModeValid ? static_cast<StackMode>(stackMode) : defaults.stackMode;
    config.maxVisible = static_cast<std::size_t>(
        settings.value(kMaxVisible, static_cast<qulonglong>(defaults.maxVisible)).toULongLong());
    config.margin = settings.value(kMargin, defaults.margin).toInt();
    config.stackSpacing = settings.value(kStackSpacing, defaults.stackSpacing).toInt();
    config.cardSize = settings.value(kCardSize, defaults.cardSize).toInt();
    config.paused = settings.value(kPaused, defaults.paused).toBool();

    return config;
}

void ConfigStore::save(const AppConfig& config) const {
    QSettings settings;

    settings.setValue(kLifetimeMs, static_cast<qlonglong>(config.lifetime.count()));
    settings.setValue(kPlacement, static_cast<int>(config.placement));
    settings.setValue(kStackMode, static_cast<int>(config.stackMode));
    settings.setValue(kMaxVisible, static_cast<qulonglong>(config.maxVisible));
    settings.setValue(kMargin, config.margin);
    settings.setValue(kStackSpacing, config.stackSpacing);
    settings.setValue(kCardSize, config.cardSize);
    settings.setValue(kPaused, config.paused);
}