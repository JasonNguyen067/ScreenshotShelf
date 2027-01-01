# ScreenshotShelf

A macOS menu bar app that shows each new screenshot as a small floating card. You can
drag a card into another app, pin it, copy it, or let it disappear by itself.

macOS shows one screenshot thumbnail for a few seconds. ScreenshotShelf keeps several on
screen for as long as you like, ready to drag wherever you need them.

Built with C++20 and Qt 6 Widgets, with a little Objective-C++ for what Qt can't do on
macOS.

> **Status:** works and in daily development. There is no installer yet, so you build it
> from source.

## Features

- **Cards for new screenshots**, stacked in a corner with the newest first
- **Drag a card into another app**, such as a browser, a chat, or a Finder folder
- **Pin** a card to keep it on screen, or close it early
- **Right-click a card** to Copy, Save As, or Move to Trash
- **Settings** for card size, lifetime, margin, position, and how many cards to show
- **Clear all cards** from any app with Control + Option + X
- **Pause** new cards from the menu bar icon
- Cards follow you to every desktop, and show over full-screen apps
- Clicking a card doesn't take focus from the app you're using

## More control than the built-in thumbnail

| You can choose | macOS | ScreenshotShelf |
|---|---|---|
| How many stay on screen | one | up to 20, as many as fit |
| How long they stay | a few seconds, fixed | 1 second to 10 minutes, or never closing |
| Which ones to keep | none | pin any of them |
| How big they are | fixed | 100 to 800 points |
| Where they appear | bottom right | bottom right, top right, or center |
| What happens after a missed drag | it goes away | it returns to its place |
| When to hide them | turn thumbnails off in Options | pause from the menu bar, or clear them with a shortcut |

For example, to send four screenshots to someone, take all four and then drag them in one
by one. There's no need to look for the files on your Desktop.

## Build and run

You need a Mac, CMake 3.21 or later, and Qt 6.11.

```bash
brew install cmake qt
cmake -S . -B build
cmake --build build
./build/ScreenshotShelf.app/Contents/MacOS/ScreenshotShelf
```

A camera icon appears in the menu bar. Take a screenshot with Cmd+Shift+3 and a card
shows up.

macOS saves a screenshot only after its own thumbnail goes away, about 5 seconds later.
To see cards straight away, press Cmd+Shift+5, open Options, and turn off Show Floating
Thumbnail.

## How it works

```
ScreenshotWatcher   notices a new screenshot on the Desktop
        ↓
ScreenshotManager   loads it, creates a card, and decides which cards stay
        ↓
LayoutEngine        works out where each card goes
        ↓
ScreenshotWindow    shows one card, with its buttons, menu, timer, and dragging
```

| Folder | What's in it |
|---|---|
| `src/watcher` | finds new screenshots, using the tag macOS puts on them |
| `src/manager` | creates, stacks, and closes cards |
| `src/layout` | card positions, as plain maths with no windows involved |
| `src/ui` | cards, the settings window, and messages |
| `src/model` | the states a card can be in, and the allowed changes between them |
| `src/config` | settings, and saving them |
| `src/macos` | the Objective-C++ code |

## Problems worth knowing about

- **Dragging.** On macOS, Qt 6.11's `QDrag::exec()` reports that a single dragged file was
  ignored even when another app accepted it. The app runs the drag through AppKit
  instead, so it knows when to close the card.
- **Hovering.** macOS doesn't send hover events to an app that isn't active, so each card
  checks the mouse position itself.
- **Half-written files.** An image that won't load yet is tried again a few times on a
  timer, without blocking the app.

## Limitations

- It only watches the Desktop, and only the main display.
- You can't draw on or crop a screenshot, which the macOS thumbnail lets you do.
- It handles screenshots, not screen recordings.
- There are no automated tests yet.
