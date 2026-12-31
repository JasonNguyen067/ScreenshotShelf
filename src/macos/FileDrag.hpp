#pragma once

class QPixmap;
class QString;
class QWidget;

namespace macos {

// Drags a file out of the window, and waits until the mouse is released.
// Returns true if another app took the file.
bool dragFile(QWidget& window, const QString& path, const QPixmap& picture);

}
