#include "macos/NativeWindow.hpp"

#include <QWidget>

#import <AppKit/AppKit.h>

namespace macos {

void makeNonActivating(QWidget& window) {
    NSView* view = reinterpret_cast<NSView*>(window.winId());
    NSWindow* nativeWindow = [view window];
    nativeWindow.styleMask |= NSWindowStyleMaskNonactivatingPanel;
}

void showOnAllDesktops(QWidget& window) {
    NSView* view = reinterpret_cast<NSView*>(window.winId());
    NSWindow* nativeWindow = [view window];

    // Qt turns on MoveToActiveSpace, and macOS doesn't allow it together with CanJoinAllSpaces.
    NSWindowCollectionBehavior behavior = nativeWindow.collectionBehavior;
    behavior &= ~NSWindowCollectionBehaviorMoveToActiveSpace;
    behavior |= NSWindowCollectionBehaviorCanJoinAllSpaces | NSWindowCollectionBehaviorFullScreenAuxiliary;
    nativeWindow.collectionBehavior = behavior;
}

}
