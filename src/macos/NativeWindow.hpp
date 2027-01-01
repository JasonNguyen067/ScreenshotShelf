#pragma once

class QWidget;

namespace macos {

// Lets a window be clicked without making our app the active one.
void makeNonActivating(QWidget& window);

// Keeps a window in view when you swipe to another desktop or a full-screen app.
void showOnAllDesktops(QWidget& window);

}
