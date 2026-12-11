#pragma once

#include "ControlNodes/ListView.h"
#include <windows.h>

namespace Luwow::Gui {

class Window;

// A tree-view control, which shows a list as a tree without lines or buttons
class ListView final : public ControlNode::ListView {
public:
    void createNative(Control* parent, size_t position) override;
    void destroyNative() override;
    void* getNativeHandle() const override { return hTree; }
    void setBounds(int left, int top, int width, int height) override;

private:
    void setItems(const std::vector<ListItem>& items) override;
    void setSelected(const std::vector<int>& path) override;
    std::vector<int> getSelected() const override;
    // TVN_SELCHANGED when the user picks an item
    static void notified(Control& control, UINT code);

    Window* window = nullptr;
    HWND hTree = nullptr;
    uint16_t id = 0;
    // While its items or selection are set, whose selection changes aren't the user's
    bool updating = false;
};

} // namespace Luwow::Gui
