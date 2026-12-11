#pragma once

#include "ControlNodes/SplitView.h"

namespace Luwow::Gui {

// macOS's split view, with its panels' views in order as its subviews
class SplitView final : public ControlNode::SplitView {
public:
    void createNative(Control* parent, size_t position) override;
    void destroyNative() override;
    void* getNativeHandle() const override { return nativeView; }
    void setBounds(int left, int top, int width, int height) override;
    // A panel's view, added at the index among its panes
    void insertPane(size_t index, void* pane);
    // A pane's view is already out of it
    void removePane();

    // From the delegate, as the divider moves
    void moved();
    // The least lengths along it its panes are given, from its MinimumPaneSizes
    int getMinimumFirst() const;
    int getMinimumSecond() const;

private:
    void setVertical(bool vertical) override;
    void setPosition(int position) override;
    // Its properties have the minimums
    void setMinimums(int first, int second) override;
    int getPosition() const override;

    void* nativeView = nullptr;
    void* nativeDelegate = nullptr;
    // Set before there are two panels to place the divider between
    int position = 0;
    // While moved puts the divider back within the minimums
    bool placing = false;
};

} // namespace Luwow::Gui
