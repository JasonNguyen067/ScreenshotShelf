cmake_minimum_required(VERSION 3.21)

project(ScreenshotShelf
    VERSION 0.1.0
    LANGUAGES CXX OBJCXX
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
    src/watcher/ScreenshotWatcher.cpp
    src/ui/ScreenshotWindow.cpp
    src/ui/MessageWindow.cpp
    src/config/ConfigStore.cpp
    src/ui/SettingsWindow.cpp
    src/manager/ScreenshotManager.cpp
    src/layout/LayoutEngine.cpp
    src/animation/AnimationEngine.cpp
    src/macos/FileDrag.mm
    src/macos/GlobalHotkey.mm
    src/macos/NativeMenu.mm
    src/macos/NativeWindow.mm
)

target_include_directories(ScreenshotShelf PRIVATE src)

target_link_libraries(ScreenshotShelf PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    "-framework AppKit"
    "-framework Carbon"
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
