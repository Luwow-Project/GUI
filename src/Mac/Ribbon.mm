#import <Cocoa/Cocoa.h>

#include "Ribbon.h"
#include "Window.h"
#include <algorithm>
#include <stdexcept>

namespace Luwow::Gui {
namespace {

NSTabView* tabViewOf(void* view) {
    return (__bridge NSTabView*)view;
}

// Runs selectionChanged when the tab selected isn't the one it last ran for
void changed(Ribbon& ribbon) {
    int selected = ribbon.getSelected();
    if (selected == ribbon.reported) return;
    ribbon.reported = selected;
    ribbon.selectionChanged();
}

// Selects the tab wanted, kept within its tabs
void select(Ribbon& ribbon) {
    int last = (int)ribbon.tabs.size() - 1;
    if (last >= 0) [tabViewOf(ribbon.nativeView) selectTabViewItemAtIndex:std::clamp(ribbon.wanted, 0, last)];
    ribbon.selecting = false;
    changed(ribbon);
}

// The tab wanted becomes the one selected, once its tabs are first put in, so a tab put in later where a tab past its
// last was wanted isn't selected
void settle(Ribbon& ribbon) {
    if (!ribbon.tabs.empty()) ribbon.wanted = ribbon.getSelected();
}

// The user picked a tab. A tab's item leaving the tab view selects another before the ribbon hears of it, its items
// and tabs differing in count meanwhile.
void picked(Ribbon& ribbon) {
    if (ribbon.selecting || (int)[tabViewOf(ribbon.nativeView) numberOfTabViewItems] != (int)ribbon.tabs.size()) return;
    ribbon.wanted = ribbon.getSelected();
    changed(ribbon);
}

} // namespace
} // namespace Luwow::Gui

// The user picking a tab, and the tab view being resized, which lays its groups out again
@interface LuwowRibbonDelegate : NSObject <NSTabViewDelegate>
@property (nonatomic, assign) Luwow::Gui::Ribbon* cppRibbon;
@end

@implementation LuwowRibbonDelegate
- (void)tabView:(NSTabView*)tabView didSelectTabViewItem:(NSTabViewItem*)item {
    (void)tabView;
    (void)item;
    if (self.cppRibbon) Luwow::Gui::picked(*self.cppRibbon);
}

- (void)frameChanged:(NSNotification*)notification {
    (void)notification;
    if (self.cppRibbon) self.cppRibbon->resized();
}
@end

namespace Luwow::Gui {

void Ribbon::createNative(Control* parent, size_t position) {
    (void)position;
    wanted = properties.SelectedTab - 1;
    NSView* contentView = (__bridge NSView*)contentViewOf(*parent);
    if (!contentView) {
        throw std::runtime_error("Parent window has no content view");
    }

    @autoreleasepool {
        NSRect frame = NSMakeRect(properties.Left, properties.Top, properties.Width, properties.Height);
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

void Ribbon::destroyNative() {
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
    tabs.clear();
}

void* Ribbon::getNativeHandle() const {
    return nativeView;
}

void Ribbon::setBounds(int left, int top, int width, int height) {
    [tabViewOf(nativeView) setFrame:NSMakeRect(left, top, width, height)];
}

void Ribbon::setSelected(int index) {
    wanted = index;
    selecting = true;
    select(*this);
    settle(*this);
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

void insertTab(Ribbon& ribbon, size_t index, RibbonTab& tab) {
    index = std::min(index, ribbon.tabs.size());
    ribbon.selecting = true;
    [tabViewOf(ribbon.nativeView) insertTabViewItem:(__bridge NSTabViewItem*)tab.nativeItem atIndex:(NSInteger)index];
    ribbon.tabs.insert(ribbon.tabs.begin() + (std::ptrdiff_t)index, &tab);
    // The tab selected stays selected when one goes before it. While its tabs are first put in, the one wanted isn't there yet.
    if ((int)index <= ribbon.wanted && ribbon.wanted < (int)ribbon.tabs.size() - 1) ++ribbon.wanted;
    select(ribbon);
}

void removeTab(Ribbon& ribbon, RibbonTab& tab) {
    auto found = std::find(ribbon.tabs.begin(), ribbon.tabs.end(), &tab);
    if (found == ribbon.tabs.end()) return;
    int index = (int)(found - ribbon.tabs.begin());
    ribbon.tabs.erase(found);
    if (index < ribbon.wanted) --ribbon.wanted;
    ribbon.selecting = true;
    select(ribbon);
    settle(ribbon);
}

} // namespace Luwow::Gui
