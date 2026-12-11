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

std::shared_ptr<ControlNode::SplitView> ControlNode::SplitView::create() {
    return std::make_shared<Gui::SplitView>();
}

void SplitView::createNative(Control* parent, size_t index) {
    (void)index;
    position = properties.DividerPosition;
    NSView* contentView = (__bridge NSView*)contentViewOf(*parent);
    if (!contentView) {
        throw std::runtime_error("Parent window has no content view");
    }

    @autoreleasepool {
        NSRect frame = NSMakeRect(properties.Left, properties.Top, properties.Width, properties.Height);
        NSSplitView* split = [[NSSplitView alloc] initWithFrame:frame];
        // Its dividers are vertical when its panels are side by side
        [split setVertical:!properties.Vertical];
        [split setDividerStyle:NSSplitViewDividerStyleThin];

        LuwowSplitViewDelegate* delegate = [[LuwowSplitViewDelegate alloc] init];
        delegate.cppSplitView = this;
        [split setDelegate:delegate];

        [contentView addSubview:split];
        nativeView = (__bridge_retained void*)split;
        nativeDelegate = (__bridge_retained void*)delegate;
    }
}

void SplitView::destroyNative() {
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
    CGFloat lowest = std::min<CGFloat>(getMinimumFirst(), available);
    CGFloat highest = std::max<CGFloat>(lowest, available - getMinimumSecond());
    CGFloat wanted = position > 0 ? position : available / 2;
    [split setPosition:std::clamp(wanted, lowest, highest) ofDividerAtIndex:0];
}

void SplitView::setMinimums(int first, int second) {
    (void)first;
    (void)second;
    setPosition(getPosition());
}

int SplitView::getMinimumFirst() const {
    return std::max(0, properties.MinimumFirst);
}

int SplitView::getMinimumSecond() const {
    return std::max(0, properties.MinimumSecond);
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

void SplitView::insertPane(size_t index, void* pane) {
    NSSplitView* split = splitViewOf(nativeView);
    NSView* view = (__bridge NSView*)pane;
    NSView* first = [[split subviews] firstObject];
    if (index == 0 && first) [split addSubview:view positioned:NSWindowBelow relativeTo:first];
    else [split addSubview:view];
    [split adjustSubviews];
    setPosition(position);
}

void SplitView::removePane() {
    [splitViewOf(nativeView) adjustSubviews];
}

// A resize that takes a panel below its minimum puts the divider back within them, which moves it again
void SplitView::moved() {
    NSSplitView* split = splitViewOf(nativeView);
    if ([[split subviews] count] >= 2 && !placing) {
        CGFloat available = std::max<CGFloat>(0, ([split isVertical] ? NSWidth([split bounds]) : NSHeight([split bounds])) - [split dividerThickness]);
        CGFloat lowest = std::min<CGFloat>(getMinimumFirst(), available);
        CGFloat highest = std::max<CGFloat>(lowest, available - getMinimumSecond());
        CGFloat now = getPosition();
        if (now < lowest || now > highest) {
            placing = true;
            [split setPosition:std::clamp(now, lowest, highest) ofDividerAtIndex:0];
            placing = false;
        }
    }
    positionChanged();
}

} // namespace Luwow::Gui
