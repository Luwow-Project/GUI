#pragma once

#include "IGuiModule.h"
#include <windows.h>

namespace Luwow::Gui {

class Window;

// A tree-view control, which shows a list as a tree without lines or buttons
class ListView : public IListView {
public:
    ListView(const ListViewDescriptor& descriptor, IControl* parent);
    ~ListView();
    void* getNativeHandle() const override { return hTree; }

    void setItems(const std::vector<ListItem>& items) override;
    void setSelected(const std::vector<int>& path) override;
    std::vector<int> getSelected() const override;
    void setBounds(int left, int top, int width, int height) override;
    void selectionChanged() {
        if (!updating && onSelectionChanged) onSelectionChanged();
    }

private:
    Window* window = nullptr;
    HWND hTree = nullptr;
    uint16_t id = 0;
    bool updating = false;
};

} // namespace Luwow::Gui
