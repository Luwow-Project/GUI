#pragma once

#include "ControlNodes/Ribbon.h"

#include <vector>

namespace Luwow::Gui {

class RibbonTab;

// macOS's tab view, its tabs' items in order as its tab view items
class Ribbon final : public ControlNode::Ribbon {
public:
    void createNative(Control* parent, size_t position) override;
    void destroyNative() override;
    void* getNativeHandle() const override { return nativeView; }
    void setBounds(int left, int top, int width, int height) override;
    void getPageSize(int& width, int& height) const override;

    // A tab whose item was made, put in at the 0-based index among its tabs
    void insertTab(size_t index, RibbonTab& tab);
    // A tab whose item is gone, which is only compared
    void removeTab(RibbonTab& tab);
    // From the delegate, as the user picks a tab
    void picked();
    // From the tab view, as it's resized
    using ControlNode::Ribbon::resized;

private:
    void setSelected(int index) override;
    int getSelected() const override;

    // Selects the tab wanted, kept within its tabs
    void select();
    // The tab wanted becomes the one selected, once its tabs are first put in, so a tab put in later where a tab
    // past its last was wanted isn't selected
    void settle();
    // Runs selectionChanged when the tab selected isn't the one it last ran for
    void changed();

    void* nativeView = nullptr;
    void* nativeDelegate = nullptr;
    // In order
    std::vector<RibbonTab*> tabs;
    // The 0-based tab set or picked last, which may be past its tabs while they're put in
    int wanted = 0;
    // The tab selectionChanged last ran for, -2 before it has
    int reported = -2;
    // While the ribbon itself selects a tab, which isn't the user picking one
    bool selecting = false;
};

} // namespace Luwow::Gui
