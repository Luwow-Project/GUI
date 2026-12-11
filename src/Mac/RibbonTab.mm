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

std::shared_ptr<ControlNode::RibbonTab> ControlNode::RibbonTab::create() {
    return std::make_shared<Gui::RibbonTab>();
}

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
    ribbon->insertTab(position, *this);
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
    if (ribbon->created) ribbon->removeTab(*this);
}

void RibbonTab::setTitle(const std::string& title) {
    [(__bridge NSTabViewItem*)nativeItem setLabel:[NSString stringWithUTF8String:title.c_str()]];
}

// RibbonGroup

std::shared_ptr<ControlNode::RibbonGroup> ControlNode::RibbonGroup::create() {
    return std::make_shared<Gui::RibbonGroup>();
}

// Its tab places it
void RibbonGroup::createNative(Control* parent, size_t position) {
    (void)position;
    frame.create(*parent, properties.Title, 0, 0, 0, 0);
}

} // namespace Luwow::Gui
