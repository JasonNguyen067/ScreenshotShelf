# Phase 3 — Animation, Physics, Displays, and Native macOS Integration

Now the project becomes much more interesting technically.

---

## 3.1 — Add an animation abstraction

**Goal.** Stop directly calling `move()` whenever layout changes.

**You learn.** Separation of target state from rendered state.

**Create.** `src/animation/AnimationEngine.hpp`, `src/animation/AnimationEngine.cpp`

```cpp
enum class AnimationPreset {
    None,
    Slide,
    Fade,
    Scale,
    Spring,
    Fall,
    Bounce
};
```

Your first animations should use Qt's framework rather than your physics engine.
`QPropertyAnimation` interpolates Qt properties, while `QAbstractAnimation` provides
lifecycle states such as Running, Paused, and Stopped.

```cpp
auto* animation =
    new QPropertyAnimation(window, "pos", window);

animation->setStartValue(start);
animation->setEndValue(target);
animation->setDuration(250);
```

**You implement.** `None`, `Slide`, and `Fade`.

**Test.** Delete the middle item in a stack and watch remaining items smoothly fill the
gap.

**Done when.** `LayoutEngine` says *where*; `AnimationEngine` determines *how* it gets
there.

**Common mistakes.** Do not put stacking arithmetic inside `AnimationEngine`.

---

## 3.2 — Implement your own PhysicsEngine

**Goal.** Build falling/bouncing behavior yourself rather than treating Qt animations as
your entire project.

**You learn.** Numerical integration, delta time, coordinate systems, simulation.

**Create.** `src/physics/PhysicsEngine.hpp`, `src/physics/PhysicsEngine.cpp`

```cpp
struct PhysicsBody {
    double x{};
    double y{};

    double vx{};
    double vy{};
};

struct PhysicsConfig {
    double gravity{1200.0};
    double restitution{0.45};
};
```

```cpp
void PhysicsEngine::step(
    PhysicsBody& body,
    double dt
) {
    body.vy += config_.gravity * dt;

    body.x += body.vx * dt;
    body.y += body.vy * dt;
}
```

That is intentionally incomplete.

**You implement.** Ground detection, bounce, settling threshold, velocity clamp, and
eventually fixed-timestep integration.

**Test.** Run the engine without a GUI for 1 second, 5 seconds, and 1000 simulation
steps; verify values do not become NaN or explode.

**Done when.** You can explain the numerical consequences of changing `dt`.

**Common mistakes.** Never make physics behavior depend purely on "pixels per frame."
Behavior should be time-based.

---

## 3.3 — Add animation controls

**Goal.** Connect the fun product layer to real engine parameters.

**You learn.** Configuration propagation.

Dashboard:

```
Animation       [ Fall ▼ ]

Speed           ─────●─────
Gravity         ───────●───
Bounce          ───●───────
Fade duration   ─────●─────
Opacity         ─────────●─
```

`AppConfig` eventually gains:

```cpp
struct AnimationConfig {
    AnimationPreset preset{
        AnimationPreset::Slide
    };

    double speed{1.0};
    double gravity{1200.0};
    double restitution{0.45};

    std::chrono::milliseconds fadeDuration{250};

    double opacity{1.0};
};
```

**You implement.** Update active behavior safely. Some settings can affect existing
windows immediately; others should only affect future screenshots. Decide explicitly.

**Test.** Change gravity while screenshots are falling.

**Done when.** Behavior is controlled from config rather than magic numbers buried in
`.cpp` files.

**Common mistakes.** Clamp inputs. Users should not be able to set gravity to infinity.

---

## 3.4 — Implement click-through mode

**Goal.** Allow floating screenshots to remain visible without intercepting mouse input.

**You learn.** Window input policy, and where framework abstractions meet native OS APIs.

Qt exposes `Qt::WindowTransparentForInput` for output-only windows and
`Qt::WindowDoesNotAcceptFocus` for focus policy.

First try Qt:

```cpp
setWindowFlag(
    Qt::WindowTransparentForInput,
    enabled
);
```

Then test carefully — changing top-level window flags while visible can have
lifecycle/platform implications.

If Qt's behavior is not satisfactory for dynamic toggling, this is an excellent
candidate for your first tiny Objective-C++ bridge. AppKit exposes
`NSWindow.ignoresMouseEvents`, whose documented purpose is making a window transparent
to mouse events.

Bridge boundary:

```cpp
// macos/NativeBridge.hpp
void setNativeClickThrough(
    QWidget& window,
    bool enabled
);
```

The `.mm` implementation can contain AppKit code while the other 95%+ of the app stays
C++.

**You implement.** Qt version first. Native fallback only after reproducing a real
limitation.

**Test.** Place the screenshot over a button in another app and click through it.

**Done when.** Click-through does not steal focus or clicks.

**Common mistakes.** Do not add Objective-C++ simply because "native sounds better."

---

## 3.5 — Add cursor and multi-monitor placement policies

**Goal.** Choose which display owns a new screenshot.

**You learn.** Virtual desktops and policy design.

```cpp
enum class DisplayPolicy {
    Primary,
    Cursor,
    FixedDisplay
    // CapturedDisplay later if you can
    // determine it accurately.
};
```

Qt gives you all current screens through `QGuiApplication::screens()`, and each
`QScreen` exposes geometry and available geometry. Qt explicitly warns that the
user-visible `QScreen::name()` should not be assumed to be a globally unique or native
display identifier.

Cursor policy can revolve around:

```cpp
const QPoint cursor = QCursor::pos();
QScreen* target = QGuiApplication::screenAt(cursor);
```

**You implement.** `Primary`, cursor display, selected display.

Do not initially promise "the exact display that was captured." A filesystem-only
watcher sees the resulting image path; it does not inherently tell your program which
physical screen was the source. Treat that as a later native-integration problem.

**Test.** Cursor on display A → capture; move to display B → capture.

**Done when.** Every placement strategy has deterministic behavior.

**Common mistakes.** Never persist `QScreen*` pointers as durable identifiers across
application sessions.

---

## 3.6 — Create per-display screenshot stacks

**Goal.** Each monitor manages its own shelf.

**You learn.** Partitioned state and dynamic resources.

```cpp
struct DisplayStack {
    QScreen* screen{};
    std::vector<ScreenshotId> items;
};
```

Better yet, avoid owning the `QScreen`; observe it.

```
Screenshot arrives
       ↓
DisplayPolicy chooses target
       ↓
StackRegistry[target]
       ↓
LayoutEngine(area for that target)
       ↓
windows placed independently
```

Qt supports enumerating screens and receiving geometry changes through `QScreen`.

**You implement.** Handle a monitor disappearing. Move its windows to the primary screen
rather than leaving them at inaccessible virtual coordinates.

**Test.**

```
external monitor connected
capture screenshots
disconnect it
```

**Done when.** No screenshot becomes permanently unreachable.

**Common mistakes.** Monitor topology is dynamic. Don't treat it as startup-only state.

---

## 3.7 — Add keyboard shortcuts in two levels

**Goal.** Support: dismiss newest, dismiss all, pin newest, copy newest, pause/resume.

**You learn.** Command routing, and the difference between application shortcuts and
true operating-system-global shortcuts.

First add application shortcuts through Qt. Keep commands independent:

```cpp
enum class Command {
    DismissNewest,
    DismissAll,
    PinNewest,
    CopyNewest,
    TogglePause
};

void ScreenshotManager::execute(Command command);
```

Then wire Qt shortcuts to those commands.

After that works, create a macOS-specific provider interface for true global shortcuts,
because system-global keyboard capture is operating-system territory rather than
something your manager should know about.

```cpp
class GlobalHotkeyProvider {
public:
    virtual ~GlobalHotkeyProvider() = default;

    virtual bool registerHotkeys() = 0;
};
```

Keep the concrete provider under `macos/`.

Do not begin by globally intercepting all keyboard events. Apple's lower-level Quartz
event-tap facilities are powerful but can interact with system privacy/accessibility
requirements depending on what you capture; a narrowly scoped hotkey implementation is
preferable.

**You implement.** App-level shortcuts first. Then research/test the minimal macOS
global-hotkey method appropriate to the versions you support.

**Test.** Global commands must work while another app has focus.

**Done when.** The manager cannot tell whether a command originated from a button, a Qt
shortcut, or a native global hotkey.

**Common mistakes.** Never put business logic inside the keyboard callback itself.

---

## 3.8 — Formalize the native macOS bridge

**Goal.** Keep native code controlled rather than letting `.mm` files spread through the
project.

**You learn.** ABI/interface boundaries and Objective-C++ interoperability.

Only now add:

```
macos/
├── NativeBridge.hpp
├── NativeWindowBridge.mm
├── FinderBridge.mm
└── GlobalHotkeyProvider.mm
```

For "Reveal in Finder," Qt can open files, but macOS provides the exact Finder-selection
behavior you want through `NSWorkspace.activateFileViewerSelecting(...)`, which
activates Finder and selects specified files.

Public C++ interface:

```cpp
namespace macos {

bool revealInFinder(
    const std::filesystem::path& path
);

void setClickThrough(
    QWidget& window,
    bool enabled
);

} // namespace macos
```

**You implement.** Keep Cocoa/AppKit imports confined to `.mm`.

**Test.** C++ code outside `macos/` should not need `#import <AppKit/AppKit.h>`.

**Done when.** Native integration behaves like a service consumed by your C++
application.

**Common mistakes.** Don't rewrite your window manager in AppKit merely because you
created one bridge.
