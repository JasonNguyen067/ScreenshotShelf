#pragma once

#include <functional>

struct OpaqueEventHotKeyRef;
struct OpaqueEventHandlerRef;

namespace macos {

// Runs a function when Control + Option + X is pressed, whichever app is active.
// It stops listening when this object is destroyed.
class GlobalHotkey {
public:
    explicit GlobalHotkey(std::function<void()> onPressed);
    ~GlobalHotkey();

    GlobalHotkey(const GlobalHotkey&) = delete;
    GlobalHotkey& operator=(const GlobalHotkey&) = delete;

    bool isRegistered() const;

private:
    std::function<void()> onPressed_;
    OpaqueEventHotKeyRef* hotkey_{nullptr};
    OpaqueEventHandlerRef* handler_{nullptr};
};

}
