# Current State

**Read this first. Update it last.**

Last updated: 2026-08-11

---

## Where we are

Project scaffolding only. No source code, no build system yet.

- Git repository initialized, nothing committed yet
- Plan split into `docs/` (see [PLAN.md](../PLAN.md))
- Next step: **1.1 — Create the C++20 + Qt + CMake project**

## Toolchain status

| Tool | Status |
|---|---|
| git 2.54.0 | ✅ installed |
| Apple clang 21.0.0 | ✅ installed |
| CMake | ❌ **not installed** — required by 1.1 (needs ≥ 3.21) |
| Qt 6.11 | ❌ **not installed** — required by 1.1 |

Neither is installed via Homebrew. Installing them is the immediate blocker for step 1.1.

## Open questions

1. **How to install Qt?** Homebrew (`brew install qt`) versus the official Qt online
   installer. These differ in where Qt lands and therefore in how CMake finds it
   (`CMAKE_PREFIX_PATH`). The plan explicitly wants you to understand this rather than
   copy build commands until one works.
2. **Qt version pin.** `CMakeLists.txt` in step 1.1 specifies `find_package(Qt6 6.11 ...)`.
   Confirm 6.11 is actually available for install; adjust the minimum if not.
3. **Truncated plan tail.** The source plan was cut off mid-5.3. Packaging, signing,
   notarization, and v2 features (history DB, search, OCR) are missing — see
   [05-testing-shipping.md](05-testing-shipping.md).

## Decisions made

None recorded yet. See [decisions/](decisions/).

## Recent gotchas

None yet.
