#import <Cocoa/Cocoa.h>

#include "SplitView.h"
#include "Window.h"
#include <algorithm>
#include <stdexcept>

// The first panel keeps its size as the split view is resized, and the second takes the rest
@interface LuwowSplitViewDelegate : NSObject <NSSplitViewDelegate>
@property (nonatomic, assign) Luwow::Gui::SplitView* cppSplitView;
@end

@implementation LuwowSplitViewDelegate
- (BOOL)splitView:(NSSplitView*)splitView shouldAdjustSizeOfSubview:(NSView*)view {
    return [[splitView subviews] count] < 2 || view != [[splitView subviews] firstObject];
}

// From the start, past the first panel's minimum, and from the end, before the second's
- (CGFloat)splitView:(NSSplitView*)splitView constrainMinCoordinate:(CGFloat)proposedMinimum ofSubviewAt:(NSInteger)index {
    (void)splitView;
    (void)index;
    return self.cppSplitView ? proposedMinimum + self.cppSplitView->getMinimumFirst() : proposedMinimum;
}

- (CGFloat)splitView:(NSSplitView*)splitView constrainMaxCoordinate:(CGFloat)proposedMaximum ofSubviewAt:(NSInteger)index {
    (void)splitView;
    (void)index;
    return self.cppSplitView ? proposedMaximum - self.cppSplitView->getMinimumSecond() : proposedMaximum;
}

- (void)splitViewDidResizeSubviews:(NSNotification*)notification {
    (void)notification;
    if (self.cppSplitView) self.cppSplitView->moved();
}
@end

namespace Luwow::Gui {

namespace {

NSSplitView* splitViewOf(void* view) {
    return (__bridge NSSplitView*)view;
}

} // namespace

SplitView::SplitView(const SplitViewDescriptor& descriptor, IControl* parent)
    : position(descriptor.DividerPosition), minimumFirst(std::max(0, descriptor.MinimumFirst)),
      minimumSecond(std::max(0, descriptor.MinimumSecond)) {
    window = windowOf(parent);

    NSView* contentView = (__bridge NSView*)contentViewOf(parent);
    if (!contentView) {
        throw std::runtime_error("Parent window has no content view");
    }

    @autoreleasepool {
        NSRect frame = NSMakeRect(descriptor.Left, descriptor.Top, descriptor.Width, descriptor.Height);
        NSSplitView* split = [[NSSplitView alloc] initWithFrame:frame];
        // Its dividers are vertical when its panels are side by side
        [split setVertical:!descriptor.Vertical];
        [split setDividerStyle:NSSplitViewDividerStyleThin];

        LuwowSplitViewDelegate* delegate = [[LuwowSplitViewDelegate alloc] init];
        delegate.cppSplitView = this;
        [split setDelegate:delegate];

        [contentView addSubview:split];
        nativeView = (__bridge_retained void*)split;
        nativeDelegate = (__bridge_retained void*)delegate;
    }
}

SplitView::~SplitView() {
    @autoreleasepool {
        if (nativeView) {
            NSSplitView* split = (__bridge_transfer NSSplitView*)nativeView;
            nativeView = nullptr;
            [split setDelegate:nil];
            [split removeFromSuperview];
        }
        if (nativeDelegate) {
            LuwowSplitViewDelegate* delegate = (__bridge_transfer LuwowSplitViewDelegate*)nativeDelegate;
            nativeDelegate = nullptr;
            delegate.cppSplitView = nullptr;
        }
    }
}

void SplitView::setVertical(bool vertical) {
    NSSplitView* split = splitViewOf(nativeView);
    [split setVertical:!vertical];
    [split adjustSubviews];
}

// 0 splits it in half, as it is when its panels are first added. Kept within the panels' minimums.
void SplitView::setPosition(int position) {
    this->position = position;
    NSSplitView* split = splitViewOf(nativeView);
    if ([[split subviews] count] < 2) return;
    CGFloat available = std::max<CGFloat>(0, ([split isVertical] ? NSWidth([split bounds]) : NSHeight([split bounds])) - [split dividerThickness]);
    CGFloat lowest = std::min<CGFloat>(minimumFirst, available);
    CGFloat highest = std::max<CGFloat>(lowest, available - minimumSecond);
    CGFloat wanted = position > 0 ? position : available / 2;
    [split setPosition:std::clamp(wanted, lowest, highest) ofDividerAtIndex:0];
}

void SplitView::setMinimums(int first, int second) {
    minimumFirst = std::max(0, first);
    minimumSecond = std::max(0, second);
    setPosition(getPosition());
}

int SplitView::getPosition() const {
    NSSplitView* split = splitViewOf(nativeView);
    NSView* first = [[split subviews] firstObject];
    if (!first) return position;
    return (int)([split isVertical] ? NSWidth([first frame]) : NSHeight([first frame]));
}

void SplitView::setBounds(int left, int top, int width, int height) {
    [splitViewOf(nativeView) setFrame:NSMakeRect(left, top, width, height)];
}

void SplitView::insertPane(size_t index, IPanel* pane) {
    NSSplitView* split = splitViewOf(nativeView);
    NSView* view = (__bridge NSView*)pane->getNativeHandle();
    NSView* first = [[split subviews] firstObject];
    if (index == 0 && first) [split addSubview:view positioned:NSWindowBelow relativeTo:first];
    else [split addSubview:view];
    [split adjustSubviews];
    setPosition(position);
}

// Its view is already out of the split view
void SplitView::removePane(IPanel* pane) {
    (void)pane;
    [splitViewOf(nativeView) adjustSubviews];
}

// A resize that takes a panel below its minimum puts the divider back within them, which moves it again
void SplitView::moved() {
    NSSplitView* split = splitViewOf(nativeView);
    if ([[split subviews] count] >= 2 && !placing) {
        CGFloat available = std::max<CGFloat>(0, ([split isVertical] ? NSWidth([split bounds]) : NSHeight([split bounds])) - [split dividerThickness]);
        CGFloat lowest = std::min<CGFloat>(minimumFirst, available);
        CGFloat highest = std::max<CGFloat>(lowest, available - minimumSecond);
        CGFloat now = getPosition();
        if (now < lowest || now > highest) {
            placing = true;
            [split setPosition:std::clamp(now, lowest, highest) ofDividerAtIndex:0];
            placing = false;
        }
    }
    std::function<void()> handler = onPositionChanged;
    if (handler) handler();
}

} // namespace Luwow::Gui
