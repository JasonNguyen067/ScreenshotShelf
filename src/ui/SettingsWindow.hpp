#pragma once

#include <QWidget>

#include "config/AppConfig.hpp"
#include "config/ConfigStore.hpp"

class QLabel;
class QSpinBox;

class SettingsWindow final : public QWidget {
public:
    SettingsWindow(AppConfig& config, const ConfigStore& store, QWidget* parent = nullptr);

private:
    void updateFitLimit();

    AppConfig& config_;
    const ConfigStore& store_;
    QSpinBox* maxVisible_;
    QLabel* fitWarning_;
};