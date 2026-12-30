#pragma once

#include <QWidget>

#include "config/AppConfig.hpp"
#include "config/ConfigStore.hpp"

class SettingsWindow final : public QWidget {
public:
    SettingsWindow(AppConfig& config, const ConfigStore& store, QWidget* parent = nullptr);

private:
    AppConfig& config_;
    const ConfigStore& store_;
};