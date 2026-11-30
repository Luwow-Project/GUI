#import <Cocoa/Cocoa.h>

#include "Ribbon.h"
#include "RibbonTab.h"
#include "Window.h"
#include <algorithm>
#include <stdexcept>

// The user picking a tab, and the tab view being resized, which lays its groups out again
@interface LuwowRibbonDelegate : NSObject <NSTabViewDelegate>
@property (nonatomic, assign) Luwow::Gui::Ribbon* cppRibbon;
@end

@implementation LuwowRibbonDelegate
- (void)tabView:(NSTabView*)tabView didSelectTabViewItem:(NSTabViewItem*)item {
    (void)tabView;
    (void)item;
    if (self.cppRibbon) self.cppRibbon->picked();
}

- (void)frameChanged:(NSNotification*)notification {
    (void)notification;
    if (self.cppRibbon) self.cppRibbon->resized();
}
@end

namespace Luwow::Gui {

namespace {

NSTabView* tabViewOf(void* view) {
    return (__bridge NSTabView*)view;
}

} // namespace

Ribbon::Ribbon(const RibbonDescriptor& descriptor, IControl* parent) : wanted(descriptor.SelectedTab - 1) {
    window = windowOf(parent);

    NSView* contentView = (__bridge NSView*)contentViewOf(parent);
    if (!contentView) {
        throw std::runtime_error("Parent window has no content view");
    }

    @autoreleasepool {
        NSRect frame = NSMakeRect(descriptor.Left, descriptor.Top, descriptor.Width, descriptor.Height);
        NSTabView* tabView = [[NSTabView alloc] initWithFrame:frame];
        LuwowRibbonDelegate* delegate = [[LuwowRibbonDelegate alloc] init];
        delegate.cppRibbon = this;
        [tabView setDelegate:delegate];
        [tabView setPostsFrameChangedNotifications:YES];
        [[NSNotificationCenter defaultCenter] addObserver:delegate selector:@selector(frameChanged:)
            name:NSViewFrameDidChangeNotification object:tabView];
        [contentView addSubview:tabView];
        nativeView = (__bridge_retained void*)tabView;
        nativeDelegate = (__bridge_retained void*)delegate;
    }
}

Ribbon::~Ribbon() {
    @autoreleasepool {
        if (nativeDelegate) {
            LuwowRibbonDelegate* delegate = (__bridge_transfer LuwowRibbonDelegate*)nativeDelegate;
            nativeDelegate = nullptr;
            delegate.cppRibbon = nullptr;
            [[NSNotificationCenter defaultCenter] removeObserver:delegate];
        }
        if (nativeView) {
            NSTabView* tabView = (__bridge_transfer NSTabView*)nativeView;
            nativeView = nullptr;
            [tabView setDelegate:nil];
            [tabView removeFromSuperview];
        }
    }
}

void Ribbon::setBounds(int left, int top, int width, int height) {
    [tabViewOf(nativeView) setFrame:NSMakeRect(left, top, width, height)];
}

void Ribbon::insertTab(size_t index, IRibbonTab* tab) {
    index = std::min(index, tabs.size());
    selecting = true;
    [tabViewOf(nativeView) insertTabViewItem:(__bridge NSTabViewItem*)static_cast<RibbonTab*>(tab)->getItem() atIndex:(NSInteger)index];
    tabs.insert(tabs.begin() + (std::ptrdiff_t)index, tab);
    // The tab selected stays selected when one goes before it. While its tabs are first put in, the one wanted isn't
    // there yet.
    if ((int)index <= wanted && wanted < (int)tabs.size() - 1) ++wanted;
    select();
}

void Ribbon::removeTab(IRibbonTab* tab) {
    auto found = std::find(tabs.begin(), tabs.end(), tab);
    if (found == tabs.end()) return;
    int index = (int)(found - tabs.begin());
    tabs.erase(found);
    if (index < wanted) --wanted;
    selecting = true;
    select();
    settle();
}

void Ribbon::setSelected(int index) {
    wanted = index;
    selecting = true;
    select();
    settle();
}

void Ribbon::settle() {
    if (!tabs.empty()) wanted = getSelected();
}

int Ribbon::getSelected() const {
    NSTabView* tabView = tabViewOf(nativeView);
    NSTabViewItem* item = [tabView selectedTabViewItem];
    return item ? (int)[tabView indexOfTabViewItem:item] : -1;
}

void Ribbon::getPageSize(int& width, int& height) const {
    NSRect content = [tabViewOf(nativeView) contentRect];
    width = (int)NSWidth(content);
    height = (int)NSHeight(content);
}

// A tab's item leaving the tab view selects another before the ribbon hears of it, its items and tabs differing in
// count meanwhile
void Ribbon::picked() {
    if (selecting || (int)[tabViewOf(nativeView) numberOfTabViewItems] != (int)tabs.size()) return;
    wanted = getSelected();
    changed();
}

void Ribbon::resized() {
    std::function<void()> handler = onResized;
    if (handler) handler();
}

void Ribbon::select() {
    if (!tabs.empty()) [tabViewOf(nativeView) selectTabViewItemAtIndex:std::clamp(wanted, 0, (int)tabs.size() - 1)];
    selecting = false;
    changed();
}

void Ribbon::changed() {
    int selected = getSelected();
    if (selected == reported) return;
    reported = selected;
    std::function<void()> handler = onSelectionChanged;
    if (handler) handler();
}

} // namespace Luwow::Gui
