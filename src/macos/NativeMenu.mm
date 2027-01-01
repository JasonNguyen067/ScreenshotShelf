#include "macos/NativeMenu.hpp"

#include <QMenu>

#import <AppKit/AppKit.h>

namespace macos {

void popUpMenu(QMenu& menu) {
    [menu.toNSMenu() popUpMenuPositioningItem:nil atLocation:[NSEvent mouseLocation] inView:nil];
}

void activateApp() {
    [NSApp activateIgnoringOtherApps:YES];
}

}
