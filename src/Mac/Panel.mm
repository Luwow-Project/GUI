#import <Cocoa/Cocoa.h>

#include "Panel.h"
#include "Window.h"
#include "SplitView.h"
#include <cmath>
#include <stdexcept>

@implementation LuwowPanelView
- (BOOL)isFlipped {
    return YES;
}
@end

namespace Luwow::Gui {

// PanelFrame

// The box is the view's first subview, so the controls added after it are drawn over it. A split view's pane is added
// by the split view.
void PanelFrame::create(Control& parent, const std::string& title, int left, int top, int width, int height) {
    NSView* contentView = inSplit ? nil : (__bridge NSView*)contentViewOf(parent);
    if (!inSplit && !contentView) {
        throw std::runtime_error("Parent window has no content view");
    }

    @autoreleasepool {
        NSRect frame = NSMakeRect(left, top, width, height);
        LuwowPanelView* view = [[LuwowPanelView alloc] initWithFrame:frame];
        NSBox* box = [[NSBox alloc] initWithFrame:[view bounds]];
        [box setBoxType:NSBoxPrimary];
        [box setAutoresizingMask:NSViewWidthSizable | NSViewHeightSizable];
        view.box = box;
        [view addSubview:box];
        [contentView addSubview:view];
        nativeView = (__bridge_retained void*)view;
    }
    setTitle(title);
}

void PanelFrame::destroy() {
    @autoreleasepool {
        if (nativeView) {
            LuwowPanelView* view = (__bridge_transfer LuwowPanelView*)nativeView;
            nativeView = nullptr;
            [view removeFromSuperview];
        }
    }
}

void PanelFrame::setTitle(const std::string& title) {
    LuwowPanelView* view = (__bridge LuwowPanelView*)nativeView;
    [view.box setTitle:[NSString stringWithUTF8String:title.c_str()]];
    [view.box setTitlePosition:title.empty() ? NSNoTitle : NSAtTop];
}

void PanelFrame::getContentInset(int& left, int& top, int& right, int& bottom) const {
    @autoreleasepool {
        NSBox* box = ((__bridge LuwowPanelView*)nativeView).box;
        NSBox* measured = [[NSBox alloc] initWithFrame:NSZeroRect];
        [measured setBoxType:[box boxType]];
        [measured setTitle:[box title]];
        [measured setTitlePosition:[box titlePosition]];
        [measured setTitleFont:[box titleFont]];
        [measured setContentViewMargins:[box contentViewMargins]];
        NSRect content = NSMakeRect(0, 0, 100, 100);
        [measured setFrameFromContentFrame:content];
        NSRect frame = [measured frame];
        left = (int)std::lround(NSMinX(content) - NSMinX(frame));
        right = (int)std::lround(NSMaxX(frame) - NSMaxX(content));
        bottom = (int)std::lround(NSMinY(content) - NSMinY(frame));
        top = (int)std::lround(NSMaxY(frame) - NSMaxY(content));
    }
}

void PanelFrame::setBounds(int left, int top, int width, int height) {
    if (inSplit) return;
    LuwowPanelView* view = (__bridge LuwowPanelView*)nativeView;
    [view setFrame:NSMakeRect(left, top, width, height)];
}

// Panel

// A split view's panel is one of its panes
void Panel::createNative(Control* parent, size_t position) {
    auto* split = dynamic_cast<SplitView*>(parent);
    frame.inSplit = split != nullptr;
    frame.create(*parent, properties.Title, properties.Left, properties.Top, properties.Width, properties.Height);
    if (split) insertPane(*split, position, frame.getView());
}

void Panel::destroyNative() {
    frame.destroy();
    auto* split = dynamic_cast<SplitView*>(parent);
    if (split && split->created) removePane(*split);
}

void* Panel::getNativeHandle() const {
    return frame.getView();
}

void Panel::setBounds(int left, int top, int width, int height) {
    frame.setBounds(left, top, width, height);
}

void Panel::setTitle(const std::string& title) {
    frame.setTitle(title);
}

void Panel::getContentInset(int& left, int& top, int& right, int& bottom) const {
    frame.getContentInset(left, top, right, bottom);
}

} // namespace Luwow::Gui
