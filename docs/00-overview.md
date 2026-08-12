# 00 — Technical Direction and Project Boundaries

Reference document. Read when making stack-level or boundary decisions.

## Stack

**C++20 + Qt 6 Widgets + CMake**, with native macOS code treated as an escape hatch
rather than the foundation.

As of August 2026, Qt 6.11 officially supports macOS 13 and later, including
macOS 26, on both Intel and Apple Silicon, using Xcode 15 / macOS 14 SDK or newer.

**Qt Widgets, not Qt Quick/QML.** Widgets keep the dashboard and screenshot windows
directly in C++. Qt Quick would introduce a declarative language layer that does not
serve the learning goal.

## What Qt should do vs. what your code should do

Qt is a framework, not the project. Let it handle low-level desktop plumbing that
would otherwise consume months. `QApplication` is specifically responsible for
receiving events from the underlying window system and dispatching them to widgets.

```
Your C++
├── Screenshot data model
├── ScreenshotManager
├── discovery/deduplication logic
├── state machine
├── placement rules
├── stack algorithms
├── maximum-visible policy
├── lifetime/scheduling policy
├── animation selection
├── physics calculations
├── event queue
├── concurrency/backpressure
├── image cache
├── performance instrumentation
└── eventually screenshot history/search

Qt
├── QApplication
├── QWidget/QMainWindow
├── image decoding/rendering
├── QFileSystemWatcher
├── QTimer
├── QScreen
├── QSettings
├── QClipboard
├── QDrag
└── threading primitives / QtConcurrent where useful

Tiny macOS bridge, only where justified
├── exact Finder "Reveal"
├── native click-through fallback
├── true system-global hotkeys
└── Vision OCR in v2
```

## Qt modules

Start with only:

```cmake
Core
Gui
Widgets
```

Later introduce:

```
Qt::Concurrent    background image/OCR work
Qt::Test          tests and benchmarks
Qt::Sql           history/search database in v2
```

Qt's SQLite driver is in-process and uses a local database file, which suits the
future screenshot-history feature without introducing a server.

**Do not begin with:** Multimedia, Network, WebEngine, QML, OpenGL, SQL — unless you
reach a feature that genuinely needs one.

## macOS behaviors you need to understand immediately

### Apple's own floating thumbnail

Apple's Screenshot utility lets the user choose the save location and whether Apple's
floating thumbnail appears. By default screenshots save to the Desktop; users change
this in Shift-Command-5 → Options. Apple also allows its floating thumbnail to be
disabled.

Onboarding should eventually tell the user:

```
For the cleanest ScreenshotShelf experience:

Shift + Command + 5
        ↓
Options
        ↓
Disable "Show Floating Thumbnail"

Optionally:
Choose a dedicated Screenshots folder
```

Otherwise users see Apple's thumbnail *and* yours simultaneously.

### Image formats

On supported Macs running macOS Tahoe 26 or later, Apple can capture SDR screenshots
as PNG or HDR screenshots as HEIF. **Support the normal SDR/PNG path first** before
promising every format.

### Clipboard-only captures

Control-Shift-Command-3/4 sends a screenshot directly to the clipboard rather than
creating the file your watcher expects. Treat clipboard-only screenshots as a future
compatibility feature, not an MVP requirement.

## Repository evolution

Do not create the final architecture immediately.

**Start:**

```
ScreenshotShelf/
├── CMakeLists.txt
└── src/
    └── main.cpp
```

**Then:**

```
ScreenshotShelf/
├── CMakeLists.txt
└── src/
    ├── main.cpp
    ├── Screenshot.hpp
    ├── ScreenshotWatcher.hpp
    ├── ScreenshotWatcher.cpp
    ├── ScreenshotWindow.hpp
    └── ScreenshotWindow.cpp
```

**Only after the MVP works:**

```
ScreenshotShelf/
├── CMakeLists.txt
│
├── src/
│   ├── main.cpp
│   │
│   ├── model/
│   │   └── Screenshot.hpp
│   │
│   ├── discovery/
│   │   ├── ScreenshotWatcher.hpp
│   │   └── ScreenshotWatcher.cpp
│   │
│   ├── manager/
│   │   ├── ScreenshotManager.hpp
│   │   └── ScreenshotManager.cpp
│   │
│   ├── layout/
│   │   ├── LayoutEngine.hpp
│   │   └── LayoutEngine.cpp
│   │
│   ├── animation/
│   │   ├── AnimationEngine.hpp
│   │   └── AnimationEngine.cpp
│   │
│   ├── physics/
│   │   ├── PhysicsEngine.hpp
│   │   └── PhysicsEngine.cpp
│   │
│   ├── ui/
│   │   ├── ScreenshotWindow.hpp
│   │   ├── ScreenshotWindow.cpp
│   │   ├── SettingsWindow.hpp
│   │   └── SettingsWindow.cpp
│   │
│   └── config/
│       ├── AppConfig.hpp
│       └── ConfigStore.cpp
│
├── tests/
│
└── macos/               # do not create until actually needed
    ├── NativeBridge.hpp
    └── NativeBridge.mm
```

That progression matters. **You want to understand why `LayoutEngine` exists before
creating it.**
