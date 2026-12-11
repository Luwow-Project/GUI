#pragma once

#include "ControlNodes/ListView.h"

namespace Luwow::Gui {

// An outline view in a scroll view, which shows a list as an outline whose items have none under them
class ListView final : public ControlNode::ListView {
public:
    void createNative(Control* parent, size_t position) override;
    void destroyNative() override;
    void* getNativeHandle() const override { return nativeOutline; }
    void setBounds(int left, int top, int width, int height) override;

    // From its delegate: the selection changed, which runs selectionChanged when the user changed it
    void selectionDidChange() {
        if (!updating) selectionChanged();
    }

private:
    void setItems(const std::vector<ListItem>& items) override;
    void setSelected(const std::vector<int>& path) override;
    std::vector<int> getSelected() const override;

    void* nativeScroll = nullptr;
    void* nativeOutline = nullptr;
    void* nativeSource = nullptr;
    bool updating = false;
};

} // namespace Luwow::Gui
