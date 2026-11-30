#pragma once

#include "IGuiModule.h"

namespace Luwow::Gui {

class Window;

// macOS's split view, with its panels' views in order as its subviews
class SplitView : public ISplitView {
public:
    SplitView(const SplitViewDescriptor& descriptor, IControl* parent);
    ~SplitView() override;
    void* getNativeHandle() const override { return nativeView; }

    void setVertical(bool vertical) override;
    void setPosition(int position) override;
    void setMinimums(int first, int second) override;
    int getPosition() const override;
    void setBounds(int left, int top, int width, int height) override;
    void insertPane(size_t index, IPanel* pane) override;
    void removePane(IPanel* pane) override;

    Window* getWindow() const { return window; }
    // From the delegate, as the divider moves
    void moved();
    int getMinimumFirst() const { return minimumFirst; }
    int getMinimumSecond() const { return minimumSecond; }

private:
    Window* window = nullptr;
    void* nativeView = nullptr;
    void* nativeDelegate = nullptr;
    // Set before there are two panels to place the divider between
    int position = 0;
    int minimumFirst = 0;
    int minimumSecond = 0;
    // While moved puts the divider back within the minimums
    bool placing = false;
};

} // namespace Luwow::Gui
