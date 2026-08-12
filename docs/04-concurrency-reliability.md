# Phase 4 — Concurrency, Reliability, and Observability

> Do not add threads to make the project sound "systems-y." Add them when measurements
> tell you the GUI thread is doing work it should not.

Qt recommends worker objects moved to `QThread` for long-lived background workers, and
offers thread-pool/high-level concurrency mechanisms for asynchronous tasks.

---

## 4.1 — Instrument before adding concurrency

**Goal.** Find out whether image processing actually blocks.

**You learn.** Measurement-driven optimization.

```cpp
QElapsedTimer timer;
timer.start();

// work

const qint64 ns = timer.nsecsElapsed();
```

`QElapsedTimer` is designed for elapsed-time measurement and tries to use monotonic
clocks, making it much better than wall-clock timestamps for measuring internal latency.

Add timing stages:

```
filesystem event observed
new file identified
image decode begins
image decode completes
window constructed
window shown
```

**You implement.** Make metrics cheap and optionally enabled.

**Test.** Compare a small screenshot versus a full-screen Retina capture.

**Done when.** You have evidence telling you where latency lives.

**Common mistakes.** Never claim "capture-to-display latency" when what you measured
begins after filesystem discovery. Label metrics precisely.

---

## 4.2 — Move expensive image work off the GUI thread

**Goal.** Keep interactions responsive during bursts.

**You learn.** Asynchronous work, futures, GUI-thread boundaries.

Qt's thread-pool facilities recycle worker threads, and Qt's threading guidance
distinguishes long-lived worker objects from high-level one-off concurrent tasks.

For image decode/thumbnail generation, a task-based approach is reasonable:

```cpp
auto future = QtConcurrent::run(
    [path] {
        return decodeAndScale(path);
    }
);
```

Then use non-blocking completion notification rather than immediately calling something
equivalent to:

```cpp
future.result(); // could defeat the point
```

on your GUI thread.

**You implement.** Connect completion back into `ScreenshotManager`. All actual
`QWidget` creation/modification remains on the GUI thread.

**Test.** Generate/copy fifty large images into the watched directory.

**Done when.** The dashboard remains interactive during background processing.

**Common mistakes.** A worker thread must not manipulate your `QWidget` hierarchy.

---

## 4.3 — Implement your own thread-safe event queue

**Goal.** Learn real C++ synchronization rather than relying exclusively on Qt
abstractions.

**You learn.**

```
std::mutex
std::condition_variable
RAII locking
producer/consumer
shutdown semantics
spurious wakeups
```

**Create.** `src/concurrency/BlockingQueue.hpp`

```cpp
template <typename T>
class BlockingQueue {
public:
    void push(T value);

    std::optional<T> pop();

    void close();

private:
    std::mutex mutex_;
    std::condition_variable cv_;
    std::deque<T> queue_;
    bool closed_{false};
};
```

Intentionally incomplete.

**You implement.** Correct `push`, blocking `pop`, and shutdown behavior.

Then use it for a background processing pipeline where it genuinely adds value:

```
watcher
  ↓
ScreenshotJob
  ↓
BlockingQueue
  ↓
worker
  ↓
DecodedScreenshot
  ↓
GUI thread
```

**Test.** Producer/consumer unit tests, including shutdown while a consumer is waiting.

**Done when.** Thread shutdown never deadlocks, and ThreadSanitizer can become a later
optional validation tool.

**Common mistakes.** `if (queue.empty()) cv.wait(...)` is usually wrong; condition
variable waits need a predicate/loop.

---

## 4.4 — Add bounded backpressure

**Goal.** Behave sanely if screenshots arrive faster than processing can finish.

**You learn.** Capacity planning and overload policy.

```
unbounded queue
     ↓

bad burst:
1,000 giant screenshots
     ↓
1,000 decode jobs
     ↓
memory explosion
```

becomes:

```
bounded queue
capacity = N

producer faster than consumer
       ↓
defined overload behavior
```

**You implement.** Decide whether the producer waits, replaces stale thumbnail work, or
drops nonessential preview work. If history is enabled later, dropping preview work must
not necessarily mean dropping the history record.

**Test.** 10, 50, and 100 captures injected as rapidly as your harness allows.

**Done when.** Memory grows predictably rather than without bound.

**Common mistakes.** "No limit" is itself an overload policy; it is usually just a bad
undocumented one.

---

## 4.5 — Implement an image/thumbnail cache

**Goal.** Avoid decoding the same screenshot repeatedly.

**You learn.** Caching, eviction, ownership, memory budgets.

**Create.** `src/cache/ImageCache.hpp`

```cpp
class ImageCache {
public:
    std::shared_ptr<const QImage> find(
        ScreenshotId id
    );

    void insert(
        ScreenshotId id,
        std::shared_ptr<const QImage> image
    );

    void erase(ScreenshotId id);
};
```

Do not implement "unlimited `unordered_map` caching." Add a budget — 64 MB, 128 MB, or
another measured limit — and later LRU eviction.

**You implement.** Track approximate byte usage and evict least-recently-used thumbnails.

**Test.** Insert more data than your limit and verify eviction.

**Done when.** Cache memory remains bounded.

**Common mistakes.** Screenshot dimensions can be huge; "only ten images" does not
necessarily mean small memory.

---

## 4.6 — Add structured logging

**Goal.** Debug what happened without sprinkling `std::cout` everywhere.

**You learn.** Observability.

Qt's `QLoggingCategory` lets you create runtime-configurable logging categories and
control categories by severity.

```cpp
Q_LOGGING_CATEGORY(
    logDiscovery,
    "screenshotshelf.discovery"
)

Q_LOGGING_CATEGORY(
    logLayout,
    "screenshotshelf.layout"
)
```

```cpp
qCDebug(logDiscovery)
    << "Detected screenshot:" << path;
```

Suggested categories:

```
screenshotshelf.discovery
screenshotshelf.manager
screenshotshelf.layout
screenshotshelf.animation
screenshotshelf.physics
screenshotshelf.cache
screenshotshelf.native
screenshotshelf.metrics
```

**You implement.** Log transitions and failures, not every frame.

**Test.** Disable animation logs while keeping error/warning messages.

**Done when.** You can reconstruct the lifecycle of one screenshot from logs.

**Common mistakes.** Logging on every 60 Hz physics step can itself create performance
problems.
