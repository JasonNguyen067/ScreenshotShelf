# Phase 2 — Configuration, Dashboard, Layout, and Interaction

Turn the hard-coded demo into a configurable product.

---

## 2.1 — Create AppConfig

**Goal.** Move behavior out of random literals.

**You learn.** Configuration modeling and separation of policy from mechanism.

**Create.** `src/config/AppConfig.hpp`

```cpp
#pragma once

#include <chrono>
#include <cstddef>

enum class Placement {
    TopRight,
    BottomRight,
    Center,
    Cursor,
    Custom
};

enum class StackMode {
    Vertical,
    Horizontal,
    Cascade,
    Disabled
};

struct AppConfig {
    std::chrono::milliseconds lifetime{10'000};

    Placement placement{Placement::BottomRight};
    StackMode stackMode{StackMode::Vertical};

    std::size_t maxVisible{5};

    int margin{20};
    int stackSpacing{12};

    bool paused{false};
};
```

**You implement.** Replace the hard-coded ten-second timer and bottom-right constant
with values from this struct.

**Test.** Temporarily modify `AppConfig` in source and verify behavior changes.

**Done when.** Behavior has one authoritative configuration object.

**Common mistakes.** Do not let UI widgets become your configuration storage.

---

## 2.2 — Persist configuration with QSettings

**Goal.** Make settings survive application restarts.

**You learn.** Serialization boundaries and persistent application state.

**Create.** `src/config/ConfigStore.hpp`, `src/config/ConfigStore.cpp`

```cpp
class ConfigStore {
public:
    [[nodiscard]]
    AppConfig load() const;

    void save(const AppConfig& config) const;
};
```

The implementation wraps `QSettings`. Qt provides `QSettings` specifically for
persistent application settings; macOS uses native property-list-backed storage.

**You implement.** Serialize lifetime, placement, max visible, stack mode, screenshot
directory, and later animation properties.

**Test.** Set something, close the program, reopen, confirm it remains.

**Done when.** Restarting does not reset your preferences.

**Common mistakes.** Do not scatter direct `QSettings` calls throughout UI and engine
code. Keep one adapter.

---

## 2.3 — Build the settings dashboard

**Goal.** Create the control panel users will actually interact with.

**You learn.** Composition, signal/slot flow, and the separation between UI
representation and domain configuration.

**Create.** `src/ui/SettingsWindow.hpp`, `src/ui/SettingsWindow.cpp`

The first dashboard should be intentionally boring:

```
┌──────────────────────────────────────┐
│ ScreenshotShelf                      │
├──────────────────────────────────────┤
│ Lifetime       [ 10 seconds ▼ ]      │
│ Placement      [ Bottom Right ▼ ]    │
│ Stack mode     [ Vertical ▼ ]        │
│ Max visible    [     5       ]       │
│ Spacing        [------●-------]      │
│                                      │
│ Watch folder   ~/Desktop    [Change] │
└──────────────────────────────────────┘
```

```cpp
auto* lifetime = new QSpinBox(this);
lifetime->setRange(1, 600);
lifetime->setValue(10);

connect(
    lifetime,
    &QSpinBox::valueChanged,
    this,
    [this](int seconds) {
        // Update config.
        // Save config.
        // Notify manager.
    }
);
```

**You implement.** Use layouts rather than absolute widget coordinates. Add only
settings that currently work.

**Test.** Change lifetime from 10 → 3 seconds and immediately capture a screenshot.

**Done when.** No recompilation is needed to change core MVP behavior.

**Common mistakes.** Do not build animation sliders for an animation engine that does
not exist yet.

---

## 2.4 — Introduce ScreenshotManager

**Goal.** Stop having `main.cpp` coordinate everything.

**You learn.** Service objects, orchestration, ownership, single responsibility.

**Create.** `src/manager/ScreenshotManager.hpp`, `src/manager/ScreenshotManager.cpp`

```cpp
class ScreenshotManager final : public QObject {
    Q_OBJECT

public:
    explicit ScreenshotManager(
        AppConfig config,
        QObject* parent = nullptr
    );

public slots:
    void onScreenshotFound(const QString& path);
    void setConfig(const AppConfig& config);

private:
    AppConfig config_;
};
```

Flow becomes:

```
ScreenshotWatcher
      │ screenshotFound(path)
      ↓
ScreenshotManager
      │
      ├─ load
      ├─ create model
      ├─ decide position
      ├─ create window
      └─ schedule dismissal
```

**You implement.** Move coordination out of `main.cpp`.

**Test.** `main.cpp` should become noticeably simpler.

**Done when.** `main()` mostly constructs dependencies and connects them.

**Common mistakes.** Do not turn `ScreenshotManager` into the final home of every
algorithm. It coordinates; `LayoutEngine`, `PhysicsEngine`, etc. do their own work.

---

## 2.5 — Extract LayoutEngine

**Goal.** Make placement a testable algorithm.

**You learn.** Pure-ish computation and testable domain logic.

**Create.** `src/layout/LayoutEngine.hpp`, `src/layout/LayoutEngine.cpp`

```cpp
class LayoutEngine {
public:
    [[nodiscard]]
    QPoint positionFor(
        const QRect& availableArea,
        const QSize& windowSize,
        Placement placement,
        int margin
    ) const;
};
```

**Do not pass a `ScreenshotWindow*` into the engine.** Its world should look like:

```
inputs:
screen rectangle
window size
placement policy
margin

output:
QPoint
```

**You implement.** `TopRight`, `BottomRight`, `Center`, `Custom`. Leave `Cursor` for
the next iteration.

**Test.** Feed fake screen rectangles such as:

```
0,0,1920,1080
-2560,0,2560,1440
0,-1080,1920,1080
```

and verify results mathematically.

**Done when.** Layout logic can be tested without creating a window.

**Common mistakes.** This is where you begin learning that GUI code does not have to be
untestable.

---

## 2.6 — Implement stacking and maximum visible screenshots

**Goal.** Support multiple captures elegantly.

**You learn.** Container management and layout algorithms.

Extend the engine:

```cpp
[[nodiscard]]
std::vector<QRect> layoutStack(
    const QRect& availableArea,
    const QSize& itemSize,
    std::size_t count,
    const AppConfig& config
) const;
```

The vertical algorithm initially resembles:

```
┌───────┐
│   A   │
└───────┘
   12 px
┌───────┐
│   B   │
└───────┘
   12 px
┌───────┐
│   C   │
└───────┘
```

Then implement `Vertical`, `Horizontal`, `Cascade`, `Disabled`.

**You implement.** Decide oldest/newest direction and define overflow policy. If
`maxVisible == 5`, screenshot six could dismiss the oldest unpinned screenshot.

**Test.** Programmatically simulate 1, 2, 3, 5, 6, 10 items.

**Done when.** No window can be laid outside the available area due solely to stacking.

**Common mistakes.** Keep layout calculation separate from animation. *"Where should it
end up?"* and *"how should it move there?"* are different questions.

---

## 2.7 — Formalize the screenshot state machine

**Goal.** Make lifetime, pinning, and dismissal predictable.

**You learn.** Finite-state-machine design.

```
             ┌──────────┐
             │ Appearing│
             └────┬─────┘
                  ↓
             ┌─────────┐
       ┌────→│ Visible │─────┐
       │     └────┬────┘     │
       │          │ pin      │ timeout
       │          ↓          ↓
       │      ┌────────┐ ┌───────────┐
       └──────│ Pinned │ │Dismissing │
       unpin  └────────┘ └─────┬─────┘
                               ↓
                            Removed
```

```cpp
bool canTransition(
    ScreenshotState from,
    ScreenshotState to
);
```

**You implement.** Write the allowed transitions explicitly and have the manager respect
them.

**Test.**

```
Visible → Pinned      valid
Pinned → Visible      valid
Visible → Dismissing  valid
Pinned → Dismissing   only explicit dismissal
```

**Done when.** A pinned screenshot never disappears because an old timer happened to
fire.

**Common mistakes.** Do not express pinning as one unrelated boolean while several other
mechanisms still believe the screenshot is dismissible.

---

## 2.8 — Add pinning and configurable lifetime

**Goal.** Deliver two of the product's biggest practical features.

**You learn.** State-dependent scheduling.

**Modify.** `ScreenshotManager`, `ScreenshotWindow`, `SettingsWindow`

```cpp
void ScreenshotManager::pin(ScreenshotId id);
void ScreenshotManager::unpin(ScreenshotId id);
void ScreenshotManager::dismiss(ScreenshotId id);
```

Use the configuration value to schedule expiration, but when it fires:

```cpp
if (screenshot.state == ScreenshotState::Pinned) {
    return;
}
```

**You implement.** Add a pin button/interaction and a "Never" lifetime option.

**Test.** Set lifetime to three seconds, pin immediately, wait thirty seconds.

**Done when.** The pinned image remains, and unpinning returns it to sensible lifetime
behavior.

**Common mistakes.** Decide explicitly whether unpinning restarts the full lifetime or
resumes the remaining lifetime. Either can work; ambiguity cannot.

---

## 2.9 — Add manual dragging

**Goal.** Let users move a floating screenshot.

**You learn.** Mouse events, coordinate spaces, interaction state.

```cpp
bool dragging_{false};
QPoint dragOffset_;
```

Override:

```cpp
void mousePressEvent(QMouseEvent*) override;
void mouseMoveEvent(QMouseEvent*) override;
void mouseReleaseEvent(QMouseEvent*) override;
```

**You implement.** Determine the offset between cursor position and window origin, then
move while dragging. Decide whether manual movement makes an item temporarily exempt
from automatic stack layout.

**Test.** Drag rapidly, across display edges, and while another screenshot appears.

**Done when.** The screenshot follows smoothly without jumping to place its upper-left
corner directly under your cursor.

**Common mistakes.** Mixing local and global coordinates is the classic failure here.

---

## 2.10 — Implement quick actions and pause mode

**Goal.** Turn the thumbnail into an actual workflow tool.

**You learn.** OS services and action routing.

First implement:

```
Copy
Move to Trash
Save As
Drag into another app
Pause ScreenshotShelf
```

Qt's clipboard is available through `QGuiApplication::clipboard()`, while `QMimeData` is
shared by clipboard and drag/drop operations. `QDrag` implements MIME-based
drag-and-drop, including cross-application transfer.

```cpp
QGuiApplication::clipboard()->setImage(image);
```

```cpp
if (!QFile::moveToTrash(path)) {
    // Surface/log failure.
}
```

Qt provides `QFile::moveToTrash()` directly.

Dragging a screenshot file starts roughly from:

```cpp
auto* mimeData = new QMimeData;
mimeData->setUrls({QUrl::fromLocalFile(path)});

auto* drag = new QDrag(this);
drag->setMimeData(mimeData);
drag->exec(Qt::CopyAction);
```

**You implement.** Decide UX: right-click menu, hover toolbar, or both.

Pause should be trivial policy:

```cpp
if (config_.paused) {
    return;
}
```

but decide clearly whether discovery continues while paused.

**Test.** Copy into Notes, drag into another app, trash, pause/resume.

**Done when.** Each quick action has one manager-level command rather than UI widgets
directly manipulating arbitrary files.

**Common mistakes.** "Delete" should use Trash for normal UX, not irreversible file
deletion.
