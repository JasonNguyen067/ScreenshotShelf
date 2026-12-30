#include "ui/SettingsWindow.hpp"

#include <QFormLayout>
#include <QSpinBox>

SettingsWindow::SettingsWindow(AppConfig& config, const ConfigStore& store, QWidget* parent)
    : QWidget(parent)
    , config_(config)
    , store_(store)
{
    setWindowTitle("ScreenshotShelf Settings");

    auto* lifetime = new QSpinBox(this);
    lifetime->setRange(1, 600);
    lifetime->setSuffix(" s");
    lifetime->setValue(static_cast<int>(
        std::chrono::duration_cast<std::chrono::seconds>(config_.lifetime).count()));

    auto* cardSize = new QSpinBox(this);
    cardSize->setRange(100, 800);
    cardSize->setSuffix(" pt");
    cardSize->setValue(config_.cardSize);

    auto* margin = new QSpinBox(this);
    margin->setRange(0, 200);
    margin->setSuffix(" pt");
    margin->setValue(config_.margin);

    auto* form = new QFormLayout(this);
    form->addRow("Lifetime", lifetime);
    form->addRow("Card size", cardSize);
    form->addRow("Margin", margin);

    connect(lifetime, &QSpinBox::valueChanged, this, [this](int seconds) {
        config_.lifetime = std::chrono::seconds{seconds};
        store_.save(config_);
    });
    connect(cardSize, &QSpinBox::valueChanged, this, [this](int points) {
        config_.cardSize = points;
        store_.save(config_);
    });
    connect(margin, &QSpinBox::valueChanged, this, [this](int points) {
        config_.margin = points;
        store_.save(config_);
    });
}