#import <Cocoa/Cocoa.h>

#include "RibbonTab.h"
#include "Ribbon.h"
#include <stdexcept>

@implementation LuwowRibbonPageView
- (BOOL)isFlipped {
    return YES;
}
@end

namespace Luwow::Gui {

RibbonTab::RibbonTab(const RibbonTabDescriptor& descriptor, IControl* parent) {
    ribbon = dynamic_cast<Ribbon*>(parent);
    if (!ribbon) throw std::runtime_error("A ribbon tab's parent must be a Ribbon");
    window = ribbon->getWindow();

    @autoreleasepool {
        LuwowRibbonPageView* page = [[LuwowRibbonPageView alloc] initWithFrame:NSZeroRect];
        NSTabViewItem* item = [[NSTabViewItem alloc] initWithIdentifier:nil];
        [item setLabel:[NSString stringWithUTF8String:descriptor.Title.c_str()]];
        [item setView:page];
        nativePage = (__bridge_retained void*)page;
        nativeItem = (__bridge_retained void*)item;
    }
}

RibbonTab::~RibbonTab() {
    @autoreleasepool {
        NSTabViewItem* item = (__bridge_transfer NSTabViewItem*)nativeItem;
        LuwowRibbonPageView* page = (__bridge_transfer LuwowRibbonPageView*)nativePage;
        nativeItem = nullptr;
        nativePage = nullptr;
        if ([item tabView]) [[item tabView] removeTabViewItem:item];
        (void)page;
    }
}

void RibbonTab::setTitle(const std::string& title) {
    [(__bridge NSTabViewItem*)nativeItem setLabel:[NSString stringWithUTF8String:title.c_str()]];
}

} // namespace Luwow::Gui
