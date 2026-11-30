#pragma once

#include "IGuiModule.h"

#include <string>

#ifdef __OBJC__
#import <Cocoa/Cocoa.h>

// A ribbon tab's page, flipped like a window's content view, which its groups are subviews of
@interface LuwowRibbonPageView : NSView
@end
#endif

namespace Luwow::Gui {

class Window;
class Ribbon;

// A tab view item with its page as its view, which the ribbon puts in its tab view
class RibbonTab : public IRibbonTab {
public:
    RibbonTab(const RibbonTabDescriptor& descriptor, IControl* parent);
    ~RibbonTab() override;
    void* getNativeHandle() const override { return nativePage; }

    void setTitle(const std::string& title) override;

    Window* getWindow() const { return window; }
    void* getItem() const { return nativeItem; }

private:
    Window* window = nullptr;
    Ribbon* ribbon = nullptr;
    void* nativeItem = nullptr;
    void* nativePage = nullptr;
};

} // namespace Luwow::Gui
