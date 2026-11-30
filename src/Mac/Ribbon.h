#pragma once

#include "IGuiModule.h"

#include <vector>

namespace Luwow::Gui {

class Window;

// macOS's tab view, its tabs' items in order as its tab view items
class Ribbon : public IRibbon {
public:
    Ribbon(const RibbonDescriptor& descriptor, IControl* parent);
    ~Ribbon() override;
    void* getNativeHandle() const override { return nativeView; }

    void setBounds(int left, int top, int width, int height) override;
    void insertTab(size_t index, IRibbonTab* tab) override;
    void removeTab(IRibbonTab* tab) override;
    void setSelected(int index) override;
    int getSelected() const override;
    void getPageSize(int& width, int& height) const override;

    Window* getWindow() const { return window; }
    // From the delegate, as the user picks a tab
    void picked();
    // From the tab view, as it's resized
    void resized();

private:
    // Selects the tab wanted, kept within its tabs
    void select();
    // The tab wanted becomes the one selected, once its tabs are first put in, so a tab put in later where a tab
    // past its last was wanted isn't selected
    void settle();
    // Runs onSelectionChanged when the tab selected isn't the one it last ran for
    void changed();

    Window* window = nullptr;
    void* nativeView = nullptr;
    void* nativeDelegate = nullptr;
    std::vector<IRibbonTab*> tabs;
    // The 0-based tab set or picked last, which may be past its tabs while they're put in
    int wanted = 0;
    // The tab onSelectionChanged last ran for, -2 before it has
    int reported = -2;
    // While the ribbon itself selects a tab, which isn't the user picking one
    bool selecting = false;
};

} // namespace Luwow::Gui
