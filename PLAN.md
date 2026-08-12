# ScreenshotShelf — Plan Index

A native macOS screenshot manager in C++20 + Qt 6 Widgets + CMake. Screenshots are
detected as they are saved, shown as borderless floating thumbnails, and managed
(pinned, stacked, animated, dismissed) from a settings dashboard.

**This file is the interface map.** It is meant to be read at the start of every
session. Detail lives in `docs/` and is read only when working on that area.

---

## Governing rule

> Do not build the final architecture on day one. You earn each abstraction only
> after the simpler version begins to hurt.

The MVP is deliberately tiny: *detect one screenshot, float it bottom-right,
dismiss it after ten seconds.* Everything else is earned.

---

## Target architecture

```
                ScreenshotShelf
                       │
        ┌──────────────┴──────────────┐
        │                             │
 Screenshot discovery             Dashboard
        │                             │
        └──────────────┬──────────────┘
                       ↓
                ScreenshotManager
                       │
       ┌───────────────┼────────────────┐
       ↓               ↓                ↓
  LayoutEngine    State/Scheduler    AnimationEngine
       │                                │
       │                          PhysicsEngine
       │                                │
       └──────────────┬─────────────────┘
                      ↓
               ScreenshotWindow
                      │
                      ↓
                  Qt / macOS

Later:
       Worker threads ─ Image cache
                    ├─ History DB
                    └─ OCR
```

---

## Components and responsibilities

| Component | Owns | Does not own |
|---|---|---|
| `Screenshot` (model) | id, path, discovery time, state | any widget, any pixels |
| `ScreenshotWatcher` | folder path, known-file set | decoding, display |
| `ScreenshotManager` | orchestration, screenshot lifetimes, command execution | layout math, animation math |
| `LayoutEngine` | *where* windows go (pure computation) | *how* they move, widget pointers |
| `AnimationEngine` | *how* windows move between positions | stacking arithmetic |
| `PhysicsEngine` | velocity/gravity/bounce integration | widgets, Qt types |
| `ScreenshotWindow` | one floating widget, its input handling | policy decisions |
| `AppConfig` / `ConfigStore` | all tunable policy, persistence | UI widgets |
| `ImageCache` | decoded images, memory budget, eviction | decode scheduling |
| `macos::` bridge | AppKit-only capabilities | anything Qt can already do |

### Key contracts

- `ScreenshotWatcher` emits `screenshotFound(QString path)` — **a path, not an image,
  not a window.** One directory-changed signal may mean zero, one, or many new files.
- `LayoutEngine` takes `(availableArea, windowSize, placement, margin)` and returns a
  `QPoint`. It never receives a `ScreenshotWindow*`. This is what makes it testable.
- `AnimationEngine` receives a start and target position. It never computes targets.
- `ScreenshotManager::execute(Command)` is the single entry point for all commands,
  whether they originate from a button, a Qt shortcut, or a native global hotkey.
- Widget creation and mutation happen **only** on the GUI thread. Workers return data.

---

## Division of labor: Qt vs. your code

Qt handles desktop plumbing (event loop, windows, image decode, timers, screens,
settings, clipboard, drag-and-drop). Your C++ owns the interesting behavior (data
model, discovery/dedup, state machine, placement, stacking, lifetime policy,
animation selection, physics, concurrency, caching, instrumentation).

Full breakdown: [docs/00-overview.md](docs/00-overview.md)

---

## Phases

| # | Phase | Steps | Detail | Status |
|---|---|---|---|---|
| 0 | Technical direction & constraints | — | [docs/00-overview.md](docs/00-overview.md) | reference |
| 1 | Foundation & minimum viable shelf | 1.1–1.9 | [docs/01-foundation-mvp.md](docs/01-foundation-mvp.md) | not started |
| 2 | Configuration, dashboard, layout, interaction | 2.1–2.10 | [docs/02-config-dashboard.md](docs/02-config-dashboard.md) | not started |
| 3 | Animation, physics, displays, native macOS | 3.1–3.8 | [docs/03-animation-physics-native.md](docs/03-animation-physics-native.md) | not started |
| 4 | Concurrency, reliability, observability | 4.1–4.6 | [docs/04-concurrency-reliability.md](docs/04-concurrency-reliability.md) | not started |
| 5 | Testing, sanitizers, shipping | 5.1–5.3+ | [docs/05-testing-shipping.md](docs/05-testing-shipping.md) | **source truncated** |

Milestone: tag `v0.1-mvp` at the end of Phase 1.

---

## Other documents

- [docs/STATE.md](docs/STATE.md) — where we are right now. Read first, update last.
- [docs/decisions/](docs/decisions/) — why things are the way they are.
- [CLAUDE.md](CLAUDE.md) — how Claude should work on this project.
