#pragma once

class QWidget;

namespace macos {

// Lets a window be clicked without making our app the active one.
void makeNonActivating(QWidget& window);

}
