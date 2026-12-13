#import <Cocoa/Cocoa.h>

#include "RibbonTab.h"
#include "Ribbon.h"

@implementation LuwowRibbonPageView
- (BOOL)isFlipped {
    return YES;
}
@end

namespace Luwow::Gui {

// RibbonTab

void RibbonTab::createNative(Control* parent, size_t position) {
    ribbon = static_cast<Ribbon*>(parent);
    @autoreleasepool {
        LuwowRibbonPageView* page = [[LuwowRibbonPageView alloc] initWithFrame:NSZeroRect];
        NSTabViewItem* item = [[NSTabViewItem alloc] initWithIdentifier:nil];
        [item setLabel:[NSString stringWithUTF8String:properties.Title.c_str()]];
        [item setView:page];
        nativePage = (__bridge_retained void*)page;
        nativeItem = (__bridge_retained void*)item;
    }
    insertTab(*ribbon, position, *this);
}

void RibbonTab::destroyNative() {
    @autoreleasepool {
        NSTabViewItem* item = (__bridge_transfer NSTabViewItem*)nativeItem;
        LuwowRibbonPageView* page = (__bridge_transfer LuwowRibbonPageView*)nativePage;
        nativeItem = nullptr;
        nativePage = nullptr;
        if ([item tabView]) [[item tabView] removeTabViewItem:item];
        (void)page;
    }
    if (ribbon->created) removeTab(*ribbon, *this);
}

void* RibbonTab::getNativeHandle() const {
    return nativePage;
}

void RibbonTab::setTitle(const std::string& title) {
    [(__bridge NSTabViewItem*)nativeItem setLabel:[NSString stringWithUTF8String:title.c_str()]];
}

// RibbonGroup

// Its tab places it
void RibbonGroup::createNative(Control* parent, size_t position) {
    (void)position;
    frame.create(*parent, properties.Title, 0, 0, 0, 0);
}

void RibbonGroup::destroyNative() {
    frame.destroy();
}

void* RibbonGroup::getNativeHandle() const {
    return frame.getView();
}

void RibbonGroup::setBounds(int left, int top, int width, int height) {
    frame.setBounds(left, top, width, height);
}

void RibbonGroup::setTitle(const std::string& title) {
    frame.setTitle(title);
}

void RibbonGroup::getContentInset(int& left, int& top, int& right, int& bottom) const {
    frame.getContentInset(left, top, right, bottom);
}

} // namespace Luwow::Gui
