#pragma once

#include "IGuiModule.h"

namespace Luwow::Gui {

class Window;

// An outline view in a scroll view, which shows a list as an outline whose items have none under them
class ListView : public IListView {
public:
    ListView(const ListViewDescriptor& descriptor, IControl* parent);
    ~ListView() override;
    void* getNativeHandle() const override { return nativeOutline; }

    void setItems(const std::vector<ListItem>& items) override;
    void setSelected(const std::vector<int>& path) override;
    std::vector<int> getSelected() const override;
    void setBounds(int left, int top, int width, int height) override;

    // The selection changed, which runs onSelectionChanged when the user did it
    void selectionChanged() {
        if (!updating && onSelectionChanged) onSelectionChanged();
    }

private:
    Window* window = nullptr;
    void* nativeScroll = nullptr;
    void* nativeOutline = nullptr;
    void* nativeSource = nullptr;
    bool updating = false;
};

} // namespace Luwow::Gui
