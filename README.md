# ScreenshotShelf

A native macOS screenshot manager. Screenshots are detected as they're saved, shown as
borderless floating thumbnails, and managed — pinned, stacked, animated, dismissed —
from a settings dashboard.

**Stack:** C++20 · Qt 6 Widgets · CMake · a small Objective-C++ bridge for the few
things AppKit does better.

> **Status:** pre-MVP. Scaffolding only — no source code yet.

## Building

Not yet buildable. Requires CMake ≥ 3.21 and Qt 6.11 (neither currently installed).

Once step 1.1 is complete:

```bash
cmake -S . -B build
cmake --build build
```

## Repository layout

| Path | What it is |
|---|---|
| [PLAN.md](PLAN.md) | Architecture, component contracts, phase index |
| [docs/](docs/) | Detailed plan, one file per phase |
| [docs/STATE.md](docs/STATE.md) | Where the project is right now |
| [docs/decisions/](docs/decisions/) | Why things are the way they are |
| [CLAUDE.md](CLAUDE.md) | How Claude should work on this project |
| `src/` | Application source (not created yet) |

## About this project

This is a learning project. The goal is not only a working application but the ability
to rebuild and explain its important pieces unaided — so the architecture is grown
deliberately, one earned abstraction at a time, rather than scaffolded up front.
