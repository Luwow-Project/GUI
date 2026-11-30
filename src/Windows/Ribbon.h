#pragma once

#include "IGuiModule.h"
#include <windows.h>
#include <string>
#include <utility>
#include <vector>

namespace Luwow::Gui {

class Window;

// A child window of its own class holding the common controls' tab control, with the tabs' pages over its display
// area, the selected one's shown.
class Ribbon : public IRibbon {
public:
    Ribbon(const RibbonDescriptor& descriptor, IControl* parent);
    ~Ribbon();
    void* getNativeHandle() const override { return hRibbon; }

    void setBounds(int left, int top, int width, int height) override;
    void insertTab(size_t index, IRibbonTab* tab) override;
    void removeTab(IRibbonTab* tab) override;
    void setSelected(int index) override;
    int getSelected() const override;
    void getPageSize(int& width, int& height) const override;

    Window* getWindow() const { return window; }
    // A tab's title changed
    void retitle(IRibbonTab* tab, const std::string& title);

private:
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
    // Runs onSelectionChanged when the tab selected isn't the one it last ran for
    void changed();

    Window* window = nullptr;
    HWND hRibbon = nullptr;
    HWND hTabs = nullptr;
    // In order, with their pages
    std::vector<std::pair<IRibbonTab*, HWND>> tabs;
    // The 0-based tab set or picked last, which may be past its tabs while they're put in
    int wanted = 0;
    // The tab onSelectionChanged last ran for, -2 before it has
    int reported = -2;
};

} // namespace Luwow::Gui
