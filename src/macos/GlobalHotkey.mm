#include "macos/GlobalHotkey.hpp"

#include <utility>

#import <Carbon/Carbon.h>

namespace macos {

GlobalHotkey::GlobalHotkey(std::function<void()> onPressed)
    : onPressed_(std::move(onPressed))
{
    // What macOS should run when the keys are pressed. It hands back "this" as userData.
    const EventHandlerUPP run = [](EventHandlerCallRef, EventRef, void* userData) -> OSStatus {
        static_cast<GlobalHotkey*>(userData)->onPressed_();
        return noErr;
    };
    const EventTypeSpec pressed{kEventClassKeyboard, kEventHotKeyPressed};
    InstallApplicationEventHandler(run, 1, &pressed, this, &handler_);

    // Which keys to listen for. The ID only matters when there are several.
    const EventHotKeyID id{'SShf', 1};
    RegisterEventHotKey(kVK_ANSI_X, controlKey | optionKey, id, GetApplicationEventTarget(), 0, &hotkey_);
}

GlobalHotkey::~GlobalHotkey() {
    if (hotkey_ != nullptr) {
        UnregisterEventHotKey(hotkey_);
    }
    if (handler_ != nullptr) {
        RemoveEventHandler(handler_);
    }
}

bool GlobalHotkey::isRegistered() const {
    return hotkey_ != nullptr;
}

}
