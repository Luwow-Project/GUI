#import <Cocoa/Cocoa.h>

#include "Panel.h"
#include "Window.h"
#include "SplitView.h"
#include "Ribbon.h"
#include "RibbonTab.h"
#include <cmath>
#include <stdexcept>

@implementation LuwowPanelView
- (BOOL)isFlipped {
    return YES;
}
@end

namespace Luwow::Gui {

Window* windowOf(IControl* parent) {
    if (auto* window = dynamic_cast<Window*>(parent)) return window;
    if (auto* panel = dynamic_cast<Panel*>(parent)) return panel->getWindow();
    if (auto* split = dynamic_cast<SplitView*>(parent)) return split->getWindow();
    if (auto* ribbon = dynamic_cast<Ribbon*>(parent)) return ribbon->getWindow();
    if (auto* tab = dynamic_cast<RibbonTab*>(parent)) return tab->getWindow();
    throw std::runtime_error("A control's parent must be a Window, a Panel, a SplitView, a Ribbon or a ribbon tab");
}

void* contentViewOf(IControl* parent) {
    if (auto* panel = dynamic_cast<Panel*>(parent)) return panel->getNativeHandle();
    if (auto* tab = dynamic_cast<RibbonTab*>(parent)) return tab->getNativeHandle();
    return windowOf(parent)->getNativeContentView();
}

// The box is the view's first subview, so the controls added after it are drawn over it. A split view's pane is added
// by the split view.
Panel::Panel(const PanelDescriptor& descriptor, IControl* parent) {
    window = windowOf(parent);
    inSplit = dynamic_cast<SplitView*>(parent) != nullptr;

    NSView* contentView = inSplit ? nil : (__bridge NSView*)contentViewOf(parent);
    if (!inSplit && !contentView) {
        throw std::runtime_error("Parent window has no content view");
    }

    @autoreleasepool {
        NSRect frame = NSMakeRect(descriptor.Left, descriptor.Top, descriptor.Width, descriptor.Height);
        LuwowPanelView* view = [[LuwowPanelView alloc] initWithFrame:frame];
        NSBox* box = [[NSBox alloc] initWithFrame:[view bounds]];
        [box setBoxType:NSBoxPrimary];
        [box setAutoresizingMask:NSViewWidthSizable | NSViewHeightSizable];
        view.box = box;
        [view addSubview:box];
        [contentView addSubview:view];
        nativeView = (__bridge_retained void*)view;
    }
    setTitle(descriptor.Title);
}

Panel::~Panel() {
    @autoreleasepool {
        if (nativeView) {
            LuwowPanelView* view = (__bridge_transfer LuwowPanelView*)nativeView;
            nativeView = nullptr;
            [view removeFromSuperview];
        }
    }
}

void Panel::setTitle(const std::string& title) {
    LuwowPanelView* view = (__bridge LuwowPanelView*)nativeView;
    [view.box setTitle:[NSString stringWithUTF8String:title.c_str()]];
    [view.box setTitlePosition:title.empty() ? NSNoTitle : NSAtTop];
}

void Panel::getContentInset(int& left, int& top, int& right, int& bottom) const {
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

void Panel::setBounds(int left, int top, int width, int height) {
    if (inSplit) return;
    LuwowPanelView* view = (__bridge LuwowPanelView*)nativeView;
    [view setFrame:NSMakeRect(left, top, width, height)];
}

} // namespace Luwow::Gui
