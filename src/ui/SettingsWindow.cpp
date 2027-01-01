#include "ui/SettingsWindow.hpp"

#include <QCheckBox>
#include <QComboBox>
#include <QFormLayout>
#include <QGuiApplication>
#include <QLabel>
#include <QScreen>
#include <QSpinBox>

#include "layout/LayoutEngine.hpp"

namespace {

constexpr int kMaxVisibleLimit = 20;

}

SettingsWindow::SettingsWindow(AppConfig& config, const ConfigStore& store, QWidget* parent)
    : QWidget(parent)
    , config_(config)
    , store_(store)
    , maxVisible_(new QSpinBox(this))
    , fitWarning_(new QLabel(this))
{
    setWindowTitle("ScreenshotShelf Settings");

    auto* lifetime = new QSpinBox(this);
    lifetime->setRange(0, 600);
    lifetime->setSpecialValueText("Never");  // shown at 0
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

    maxVisible_->setRange(1, kMaxVisibleLimit);
    maxVisible_->setValue(static_cast<int>(config_.maxVisible));

    auto* placement = new QComboBox(this);
    placement->addItem("Bottom Right", toInt(Placement::BottomRight));
    placement->addItem("Top Right", toInt(Placement::TopRight));
    placement->addItem("Center", toInt(Placement::Center));
    placement->setCurrentIndex(placement->findData(toInt(config_.placement)));

    auto* clearPinned = new QCheckBox("Clear all also closes pinned cards", this);
    clearPinned->setChecked(config_.clearPinned);

    auto* form = new QFormLayout(this);
    form->addRow("Lifetime", lifetime);
    form->addRow("Card size", cardSize);
    form->addRow("Margin", margin);
    form->addRow("Max visible", maxVisible_);
    form->addRow("Placement", placement);
    form->addRow(clearPinned);
    form->addRow(fitWarning_);

    connect(lifetime, &QSpinBox::valueChanged, this, [this](int seconds) {
        config_.lifetime = std::chrono::seconds{seconds};
        store_.save(config_);
    });
    connect(cardSize, &QSpinBox::valueChanged, this, [this](int points) {
        config_.cardSize = points;
        store_.save(config_);
        updateFitLimit();
    });
    connect(margin, &QSpinBox::valueChanged, this, [this](int points) {
        config_.margin = points;
        store_.save(config_);
        updateFitLimit();
    });
    connect(maxVisible_, &QSpinBox::valueChanged, this, [this](int count) {
        config_.maxVisible = static_cast<std::size_t>(count);
        store_.save(config_);
        updateFitLimit();
    });
    connect(placement, &QComboBox::currentIndexChanged, this, [this, placement](int index) {
        config_.placement = placementFromInt(placement->itemData(index).toInt(), config_.placement);
        store_.save(config_);
        updateFitLimit();
    });

    connect(clearPinned, &QCheckBox::toggled, this, [this](bool on) {
        config_.clearPinned = on;
        store_.save(config_);
    });

    updateFitLimit();
}

void SettingsWindow::updateFitLimit() {
    const QScreen* screen = QGuiApplication::primaryScreen();
    if (screen == nullptr) {
        fitWarning_->hide();
        return;
    }

    // Estimate with full-screen screenshots, which have the same shape as the screen.
    const QSize card = screen->size().scaled(config_.cardSize, config_.cardSize, Qt::KeepAspectRatio);
    const std::vector<QSize> cards(kMaxVisibleLimit, card);
    const int fits = static_cast<int>(LayoutEngine{}.layoutStack(screen->availableGeometry(), cards, config_).size());

    // If the current value is too high, this lowers it, which saves the new value.
    maxVisible_->setMaximum(fits);

    fitWarning_->setText(QString("At this card size, only %1 fit on your screen,\nso Max visible can't go higher.").arg(fits));
    fitWarning_->setVisible(fits < kMaxVisibleLimit && maxVisible_->value() == fits);
}
