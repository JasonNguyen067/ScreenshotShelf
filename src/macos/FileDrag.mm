#include "macos/FileDrag.hpp"

#include <QCoreApplication>
#include <QCursor>
#include <QEventLoop>
#include <QMouseEvent>
#include <QPixmap>
#include <QPointer>
#include <QWidget>
#include <QWindow>

#import <AppKit/AppKit.h>

// macOS talks to this object during the drag, and tells it how the drag ended.
@interface FileDragSource : NSObject <NSDraggingSource>
@property(nonatomic) QEventLoop* loop;
@property(nonatomic) BOOL accepted;
@end

@implementation FileDragSource

- (NSDragOperation)draggingSession:(NSDraggingSession*)session sourceOperationMaskForDraggingContext:(NSDraggingContext)context {
    return NSDragOperationCopy;
}

- (void)draggingSession:(NSDraggingSession*)session endedAtPoint:(NSPoint)point operation:(NSDragOperation)operation {
    self.accepted = operation != NSDragOperationNone;
    self.loop->quit();
}

@end

namespace macos {

// QDrag can't be used here. On macOS its exec() says IgnoreAction for a single file even
// when another app took it (seen in Qt 6.11.1), so we couldn't tell a drop from a miss.
bool dragFile(QWidget& window, const QString& path, const QPixmap& picture) {
    NSEvent* event = [NSApp currentEvent];
    if (event == nil || (event.type != NSEventTypeLeftMouseDragged && event.type != NSEventTypeLeftMouseDown)) {
        return false;
    }

    NSView* view = reinterpret_cast<NSView*>(window.winId());
    const NSSize size = NSMakeSize(window.width(), window.height());

    CGImageRef cgImage = picture.toImage().toCGImage();
    NSImage* image = [[[NSImage alloc] initWithCGImage:cgImage size:size] autorelease];
    CGImageRelease(cgImage);

    NSURL* url = [NSURL fileURLWithPath:path.toNSString()];
    NSDraggingItem* item = [[[NSDraggingItem alloc] initWithPasteboardWriter:url] autorelease];
    [item setDraggingFrame:NSMakeRect(0, 0, size.width, size.height) contents:image];

    QEventLoop loop;
    FileDragSource* source = [[FileDragSource alloc] init];
    source.loop = &loop;

    const QPointer<QWidget> guard(&window);
    NSDraggingSession* session = [view beginDraggingSessionWithItems:@[ item ] event:event source:source];
    session.animatesToStartingPositionsOnCancelOrFail = YES;
    loop.exec();

    const bool accepted = source.accepted;
    [source release];

    // macOS keeps the mouse release for itself, so tell Qt the button is up again.
    if (guard != nullptr && window.windowHandle() != nullptr) {
        const QPointF global = QCursor::pos();
        const QPointF local = window.mapFromGlobal(global);
        QMouseEvent release(QEvent::MouseButtonRelease, local, global, Qt::LeftButton, Qt::NoButton, Qt::NoModifier);
        QCoreApplication::sendEvent(window.windowHandle(), &release);
    }

    return accepted;
}

}
