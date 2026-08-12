# Phase 5 — Testing, Sanitizers, and Shipping

> ⚠️ **This document is incomplete.** The source plan was truncated partway through
> step 5.3. Everything below 5.3's CMake snippet is missing, along with any steps after
> it (likely: packaging, code signing/notarization, app bundle deployment, and v2
> features such as screenshot history, search, and Vision OCR). See
> [STATE.md](STATE.md) — recovering the tail is an open task.

---

## 5.1 — Start Qt Test

**Goal.** Build automatic tests before the algorithms become complicated.

**You learn.** Unit tests, test targets, signal testing, benchmark separation.

Qt Test provides a C++ API for testing and benchmarking Qt applications and includes
tools such as `QSignalSpy`.

```cmake
find_package(Qt6 REQUIRED COMPONENTS Test)

target_link_libraries(
    ScreenshotShelfTests
    PRIVATE Qt6::Test
)
```

Test first:

```
LayoutEngine
state transitions
AppConfig serialization
BlockingQueue
PhysicsEngine
max-visible policy
```

```cpp
void LayoutTest::bottomRight()
{
    LayoutEngine engine;

    const QRect screen{0, 0, 1920, 1080};
    const QSize window{300, 200};

    const QPoint result = /* call engine */;

    QCOMPARE(result, /* expected */);
}
```

**You implement.** Build meaningful edge cases.

**Test.** `ctest --test-dir build`

**Done when.** Pure algorithms can be changed without manually taking twenty
screenshots.

**Common mistakes.** Use Qt Test first, not Qt Test + GoogleTest simultaneously. Add
GoogleTest later only if your pure C++ core grows enough to justify it.

---

## 5.2 — Create dedicated stress tests and benchmarks

**Goal.** Separate correctness from performance.

**You learn.** Reproducible benchmarking.

Qt's own best practices recommend placing benchmark tests separately from ordinary
functional tests; Qt Test also exposes `QBENCHMARK`.

```
tests/
├── unit/
│   ├── LayoutTest.cpp
│   ├── StateMachineTest.cpp
│   └── QueueTest.cpp
│
└── benchmarks/
    ├── LayoutBenchmark.cpp
    ├── PhysicsBenchmark.cpp
    └── CacheBenchmark.cpp
```

**You implement.** Benchmark:

```
layout of 1/10/100/1000 objects
10,000 physics steps
cache hit/miss
100 event enqueue/dequeue operations
```

**Test.** Re-run benchmarks several times and record hardware/build configuration.

**Done when.** Performance comparisons are reproducible.

**Common mistakes.** Never compare Debug benchmark results against Release results and
call it an optimization.

---

## 5.3 — Add AddressSanitizer and UndefinedBehaviorSanitizer

**Goal.** Catch memory/UB problems before users do.

**You learn.** Runtime instrumentation.

Clang's AddressSanitizer detects heap/stack/global out-of-bounds access and use-after-free;
UndefinedBehaviorSanitizer instruments operations that can invoke undefined behavior.

```cmake
option(
    ENABLE_SANITIZERS
    "Enable ASan and UBSan"
    OFF
)

if(ENABLE_SANITIZERS)
    target_compile_options(
        ScreenshotShelf PRIVATE
        -fsanitize=address,undefined
        -fno-omit-frame-pointer
    )

    target_link_options(
        ScreenshotShelf PRIVATE
        -fsanitize=address,undefined
    )
endif()
```

Apply equivalent options to the test targets.

**You implement.** Make this reusable through a small CMake helper rather than
copy/pasting forever.

**Test.**

```bash
cmake -S . -B build-asan \
  -DENABLE_SANITIZERS=ON \
  -DCMAKE_BUILD_TYPE=Debug

cmake --build build-asan
ctest --test-dir build-asan
```

**Done when.** Your complete test suite passes cleanly under both sanitizers.

*(Source truncated at this point — the original text was cut off mid-sentence here.)*

---

## Missing tail — to recover

Not present in the pasted source. Expected to cover some of:

- 5.4+ — remaining testing/reliability steps
- Packaging: `macdeployqt`, `.app` bundle deployment, `Info.plist`
- Code signing and notarization
- Release build configuration
- v2 features referenced earlier in the plan: screenshot history DB (Qt::Sql/SQLite),
  search, Vision OCR, clipboard-only capture support
