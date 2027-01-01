#pragma once

class QMenu;

namespace macos {

// Shows a menu at the mouse and waits until it closes. Uses a real macOS menu, because
// it works while another app is active.
void popUpMenu(QMenu& menu);

// Makes our app the active one, for windows the user needs to type in.
void activateApp();

}
