#include "macos/NativeWindow.hpp"

#include <QWidget>

#import <AppKit/AppKit.h>

namespace macos {

void makeNonActivating(QWidget& window) {
    NSView* view = reinterpret_cast<NSView*>(window.winId());
    NSWindow* nativeWindow = [view window];
    nativeWindow.styleMask |= NSWindowStyleMaskNonactivatingPanel;
}

}
