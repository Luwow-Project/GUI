#pragma once

#include "IGuiModule.h"

#ifdef __OBJC__
#import <Cocoa/Cocoa.h>

// A panel's view, which its controls are subviews of, over a box drawing its border and title
@interface LuwowPanelView : NSView
@property (nonatomic, strong) NSBox* box;
@end
#endif

namespace Luwow::Gui {

class Window;

class Panel : public IPanel {
public:
    Panel(const PanelDescriptor& descriptor, IControl* parent);
    ~Panel() override;
    void* getNativeHandle() const override { return nativeView; }

    void setTitle(const std::string& title) override;
    void setBounds(int left, int top, int width, int height) override;
    void getContentInset(int& left, int& top, int& right, int& bottom) const override;

    Window* getWindow() const { return window; }

private:
    Window* window = nullptr;
    void* nativeView = nullptr;
    // One of a split view's panes, which the split view places
    bool inSplit = false;
};

} // namespace Luwow::Gui
