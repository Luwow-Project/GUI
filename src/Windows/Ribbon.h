#pragma once

#include "ControlNodes/Ribbon.h"
#include <windows.h>
#include <string>
#include <vector>

namespace Luwow::Gui {

class Window;
class RibbonTab;

// A child window of its own class holding the common controls' tab control, with the tabs' pages over its display
// area, the selected one's shown.
class Ribbon final : public ControlNode::Ribbon {
public:
    void createNative(Control* parent, size_t position) override;
    void destroyNative() override;
    void* getNativeHandle() const override { return hRibbon; }
    void setBounds(int left, int top, int width, int height) override;
    void getPageSize(int& width, int& height) const override;

    // A tab whose page was made with the ribbon as its parent, put in at the 0-based index among its tabs
    void insertTab(size_t index, RibbonTab& tab);
    // A tab whose page is gone, which is only compared
    void removeTab(RibbonTab& tab);
    // A tab's title changed
    void retitle(RibbonTab& tab);

private:
    void setSelected(int index) override;
    int getSelected() const override;

    static LRESULT CALLBACK Proc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);
    // The area below the tabs, from its client area's top left
    RECT pageArea() const;
    // Selects the tab wanted, kept within its tabs
    void select();
    // The tab wanted becomes the one selected, once its tabs are first put in, so a tab put in later where a tab
    // past its last was wanted isn't selected
    void settle();
    // Sizes the tab control and the pages, showing the selected one's
    void layout();
    // Runs selectionChanged when the tab selected isn't the one it last ran for
    void changed();

    Window* window = nullptr;
    HWND hRibbon = nullptr;
    HWND hTabs = nullptr;
    // In order
    std::vector<RibbonTab*> tabs;
    // The 0-based tab set or picked last, which may be past its tabs while they're put in
    int wanted = 0;
    // The tab selectionChanged last ran for, -2 before it has
    int reported = -2;
};

} // namespace Luwow::Gui
