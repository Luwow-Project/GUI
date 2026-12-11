#pragma once

#include "ControlNodes/Ribbon.h"
#include "Panel.h"

#ifdef __OBJC__
#import <Cocoa/Cocoa.h>

// A ribbon tab's page, flipped like a window's content view, which its groups are subviews of
@interface LuwowRibbonPageView : NSView
@end
#endif

namespace Luwow::Gui {

class Ribbon;

// A tab view item with its page as its view, which the ribbon puts in its tab view
class RibbonTab final : public ControlNode::RibbonTab {
public:
    void createNative(Control* parent, size_t position) override;
    void destroyNative() override;
    void* getNativeHandle() const override { return nativePage; }

    void* getItem() const { return nativeItem; }

private:
    void setTitle(const std::string& title) override;

    Ribbon* ribbon = nullptr;
    void* nativeItem = nullptr;
    void* nativePage = nullptr;
};

// A frame like a Panel's on a ribbon tab's page
class RibbonGroup final : public ControlNode::RibbonGroup {
public:
    void createNative(Control* parent, size_t position) override;
    void destroyNative() override { frame.destroy(); }
    void* getNativeHandle() const override { return frame.getView(); }
    void setBounds(int left, int top, int width, int height) override { frame.setBounds(left, top, width, height); }

private:
    void setTitle(const std::string& title) override { frame.setTitle(title); }
    void getContentInset(int& left, int& top, int& right, int& bottom) const override {
        frame.getContentInset(left, top, right, bottom);
    }

    PanelFrame frame;
};

} // namespace Luwow::Gui
