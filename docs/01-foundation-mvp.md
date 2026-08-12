# Phase 1 — Foundation and Minimum Viable Shelf

**Goal of the whole phase, stated precisely:**

> Take a normal macOS screenshot, detect the resulting file, open the image in a
> borderless floating Qt window in the lower-right corner, and automatically dismiss
> it after ten seconds.

No dashboard. No physics. No pinning. No multi-monitor policies. Get that working first.

End of phase: tag `v0.1-mvp`.

---

## 1.1 — Create the C++20 + Qt + CMake project

**Goal.** Produce a `.app` bundle that compiles and launches.

**You learn.** CMake targets, compiler configuration, C++ language standards, linking
a framework, and the difference between build configuration and source code.

**Files.**

```
CMakeLists.txt
src/main.cpp
```

Qt recommends its CMake integration around `find_package`, `qt_standard_project_setup()`,
and `qt_add_executable()`. `qt_add_executable()` wraps CMake's executable command with
Qt/platform-specific handling.

**Starter code.**

```cmake
cmake_minimum_required(VERSION 3.21)

project(ScreenshotShelf
    VERSION 0.1.0
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(Qt6 6.11 REQUIRED COMPONENTS
    Core
    Gui
    Widgets
)

qt_standard_project_setup()

qt_add_executable(ScreenshotShelf MACOSX_BUNDLE
    src/main.cpp
)

target_link_libraries(ScreenshotShelf PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
)

target_compile_options(ScreenshotShelf PRIVATE
    $<$<COMPILE_LANG_AND_ID:CXX,AppleClang,Clang>:
        -Wall
        -Wextra
        -Wpedantic
        -Wconversion
        -Wshadow
    >
)
```

**What the boilerplate does.** Requires C++20, locates Qt, creates the macOS
application target, links the three modules you need, emits `compile_commands.json`
for tooling, and enables useful compiler warnings. Qt 6.11's documented macOS
configuration supports both arm64 and Intel.

**You implement.** Install/configure Qt and make CMake find it. Learn what
`CMAKE_PREFIX_PATH` or your IDE's Qt kit is doing rather than copying random build
commands until one works.

**Test.**

```bash
cmake -S . -B build
cmake --build build
```

**Done when.** The target builds with zero errors and you understand where the
executable/app bundle was produced.

**Common mistakes.** Do not disable warnings because they are annoying. Do not enable
`-Werror` yet. Do not add five libraries you might someday use.

---

## 1.2 — Create the Qt event loop

**Goal.** Display one ordinary Qt window.

**You learn.** The GUI main thread, event loops, object lifetime, and why desktop
applications are event-driven rather than a giant `while` loop you control directly.

**Modify.** `src/main.cpp`

```cpp
#include <QApplication>
#include <QLabel>

int main(int argc, char* argv[])
{
    QApplication app(argc, argv);

    QApplication::setOrganizationName("YourName");
    QApplication::setApplicationName("ScreenshotShelf");

    QLabel label("ScreenshotShelf is running");
    label.resize(320, 100);
    label.show();

    return app.exec();
}
```

`QApplication` initializes GUI application behavior and dispatches underlying
operating-system events to Qt widgets.

**You implement.** Change window text and size. Add a button yourself. Connect its
`clicked` signal to something simple.

**Test.** Launch it, interact with it, close it, verify the process exits correctly.

**Done when.** You can explain what `app.exec()` is doing and why your program is not
"stuck" there.

**Common mistakes.** Do not manually write a rendering loop. Do not put expensive work
directly before or inside event callbacks.

---

## 1.3 — Introduce the Screenshot domain model

**Goal.** Stop thinking about screenshots as merely filenames.

**You learn.** Data modeling, enums, explicit state, value types, and the beginnings
of a state machine.

**Create.** `src/Screenshot.hpp`

```cpp
#pragma once

#include <QDateTime>
#include <QString>
#include <cstdint>

enum class ScreenshotState {
    Appearing,
    Visible,
    Pinned,
    Dismissing
};

struct Screenshot {
    std::uint64_t id{};
    QString path;
    QDateTime discoveredAt;
    ScreenshotState state{ScreenshotState::Appearing};
};
```

**What it does.** Describes your application's idea of a screenshot independently from
the actual floating window.

**You implement.** Add only properties you genuinely need in the next few steps. Do not
add gravity, velocity, display IDs, OCR text, tags, or database IDs yet.

**Test.** Construct one in `main.cpp`, print its path/state, ensure the project still
builds cleanly.

**Done when.** You understand why `Screenshot` and `ScreenshotWindow` should eventually
be separate objects.

**Common mistakes.** Avoid turning this into a "god struct" containing every future
feature.

---

## 1.4 — Establish a screenshot directory

**Goal.** Make the screenshot location explicit instead of hard-coding your own Desktop
path.

**You learn.** Filesystem boundaries and configuration versus application logic.

For the first iteration, use the Desktop because Apple saves screenshots there by
default. Later the dashboard should let the user select the same folder configured
through Apple's Screenshot Options.

**Modify.** `src/main.cpp`

```cpp
#include <QStandardPaths>

const QString screenshotFolder =
    QStandardPaths::writableLocation(
        QStandardPaths::DesktopLocation
    );
```

`QStandardPaths` exists to locate platform-appropriate standard directories instead of
hard-coding paths such as `/Users/bob/Desktop`.

**You implement.** Print and verify the folder. Later replace it with persisted
configuration.

**Test.** Run it from another user account, or at least confirm no username appears in
your source.

**Done when.** Your application determines the Desktop dynamically.

**Common mistakes.** Do not identify screenshots solely by assuming the English prefix
`"Screen Shot"`. Filename behavior varies with user configuration and localization. A
dedicated screenshot directory will eventually be a cleaner product experience.

---

## 1.5 — Detect directory changes

**Goal.** Notice that something changed after a screenshot is saved.

**You learn.** Observer/event-driven programming and filesystem notifications.

**Create.** `src/ScreenshotWatcher.hpp`, `src/ScreenshotWatcher.cpp`

```cpp
#pragma once

#include <QFileSystemWatcher>
#include <QObject>
#include <QSet>
#include <QString>

class ScreenshotWatcher final : public QObject {
    Q_OBJECT

public:
    explicit ScreenshotWatcher(
        QString folder,
        QObject* parent = nullptr
    );

signals:
    void screenshotFound(const QString& path);

private slots:
    void rescan();

private:
    QString folder_;
    QFileSystemWatcher watcher_;
    QSet<QString> knownFiles_;
};
```

Constructor idea:

```cpp
watcher_.addPath(folder_);

connect(
    &watcher_,
    &QFileSystemWatcher::directoryChanged,
    this,
    &ScreenshotWatcher::rescan
);
```

`QFileSystemWatcher::directoryChanged()` reports when a watched directory or its
contents change.

**The key architecture decision:**

```
directoryChanged
       ↓
"Something changed"
       ↓
rescan folder
       ↓
compare current filenames
against known filenames
       ↓
identify new file(s)
```

Do **not** design `one directoryChanged signal == exactly one screenshot`. The signal
says the directory changed, not which individual screenshot object you should create.

**You implement.** On construction, snapshot existing files into `knownFiles_`. In
`rescan()`, find candidate image paths that were not previously known.

**Test.** Create one PNG manually. Then take a screenshot. Then take five rapidly.

**Done when.** Each new candidate path is emitted once, with no existing Desktop files
emitted on startup.

**Common mistakes.** Do not show every existing screenshot at startup. Do not assume
exactly one change per callback. Do not scan expensive image contents on the GUI thread
yet.

---

## 1.6 — Load the image safely

**Goal.** Turn the new path into image data.

**You learn.** File-I/O failure handling and asynchronous event timing.

**Modify.** `src/main.cpp`, or create a tiny loader only if the code becomes messy.

```cpp
#include <QImage>

QImage image(path);

if (image.isNull()) {
    // Do not crash.
    // Schedule a limited retry.
    return;
}
```

A filesystem notification means you observed a filesystem change; your design should
not rely on it as a transactional guarantee that every consumer can immediately decode
the new file. A short bounded retry through the event loop is a sensible defensive
policy rather than sleeping the GUI thread. *(This is an engineering inference from the
watcher semantics, not a special macOS guarantee.)*

Starter structure — not the final algorithm:

```cpp
if (image.isNull()) {
    QTimer::singleShot(
        std::chrono::milliseconds{50},
        this,
        [this, path] {
            tryLoadAgain(path);
        }
    );
}
```

**You implement.** Limit retries — for example, a handful over several hundred
milliseconds — and log a permanent failure.

**Test.** Valid PNGs, a corrupt `.png`, a rapidly created screenshot, a deleted file.

**Done when.** Invalid input fails cleanly rather than crashing or blocking forever.

**Common mistakes.** Never `sleep_for()` on the GUI thread. Never retry indefinitely.

---

## 1.7 — Build the first ScreenshotWindow

**Goal.** Show the detected screenshot in its own borderless floating window.

**You learn.** Top-level window flags, QObject/widget ownership, image scaling.

**Create.** `src/ScreenshotWindow.hpp`, `src/ScreenshotWindow.cpp`

```cpp
#pragma once

#include <QImage>
#include <QLabel>
#include <QWidget>

class ScreenshotWindow final : public QWidget {
public:
    explicit ScreenshotWindow(
        const QImage& image,
        QWidget* parent = nullptr
    );
};
```

Constructor starting point:

```cpp
ScreenshotWindow::ScreenshotWindow(
    const QImage& image,
    QWidget* parent
) : QWidget(parent)
{
    setWindowFlags(
        Qt::Tool |
        Qt::FramelessWindowHint |
        Qt::WindowStaysOnTopHint |
        Qt::WindowDoesNotAcceptFocus
    );

    setAttribute(Qt::WA_ShowWithoutActivating);
    setAttribute(Qt::WA_MacAlwaysShowToolWindow);

    // You build the QLabel/image layout here.
}
```

Qt documents `Qt::Tool` as mapping to an `NSPanel`-style tool window on macOS;
`WA_MacAlwaysShowToolWindow` keeps tool windows visible even when the application is
inactive, and `WA_ShowWithoutActivating` exists specifically to show without activating.

**You implement.** Put a `QLabel` in the window, turn the `QImage` into a pixmap,
preserve aspect ratio, constrain enormous screenshots, add modest margins/rounded
styling later.

**Test.** Screenshots of different dimensions.

**Done when.** A screenshot appears without a title bar and without stealing keyboard
focus from the application you were using.

**Common mistakes.** Do not show a full-resolution 6K screenshot at natural dimensions.
Do not make the popup become your active application on every capture.

---

## 1.8 — Position it in the bottom-right

**Goal.** Reproduce the MVP's first placement mode correctly.

**You learn.** Desktop coordinate systems and available screen geometry.

**Modify.** `ScreenshotWindow.cpp`

```cpp
void moveBottomRight(
    QWidget& window,
    QScreen& screen,
    int margin
) {
    const QRect area = screen.availableGeometry();

    const int x =
        area.right() - window.width() - margin + 1;

    const int y =
        area.bottom() - window.height() - margin + 1;

    window.move(x, y);
}
```

Use `QScreen::availableGeometry()` rather than hard-coded resolution because it excludes
areas reserved by the desktop/window manager. `QGuiApplication::screens()` gives you the
current screens.

For the MVP:

```cpp
QScreen* screen = QGuiApplication::primaryScreen();
```

Later you replace that choice with a screen policy.

**You implement.** Handle a null screen defensively and decide on a margin.

**Test.** Change resolution and Dock placement. With an external display, verify the
window stays inside its target screen.

**Done when.** The window sits visibly inside the lower-right available desktop area
without hard-coded monitor dimensions.

**Common mistakes.** Do not assume desktop origin `(0,0)` describes every monitor.
Multi-monitor virtual coordinates can be negative or offset.

---

## 1.9 — Automatically dismiss after ten seconds

**Goal.** Finish the true minimum product.

**You learn.** Timers and object lifetime under an event loop.

**Modify.** `ScreenshotWindow.cpp`

```cpp
QTimer::singleShot(
    std::chrono::seconds{10},
    this,
    &QWidget::close
);
```

Qt's timer infrastructure is event-loop based. `QTimer` can be precise, but operating
system load means timing should not be treated as hard real-time behavior.

**You implement.** Decide who ultimately owns/deletes the closed popup. Learn
`Qt::WA_DeleteOnClose`, Qt parent ownership, and `QPointer` before casually mixing Qt
ownership with raw owning pointers.

**Test.**

```
take screenshot
↓
window appears
↓
wait
↓
~10 seconds later
↓
window closes
```

Also capture three screenshots several seconds apart.

**Done when.** All three appear and independently disappear approximately ten seconds
after they appear.

**Common mistakes.** Do not use `std::this_thread::sleep_for(10s)`. That freezes your
event loop.

---

At this point, stop and tag the repository:

```bash
git tag v0.1-mvp
```

You now have a real application rather than architecture diagrams.
