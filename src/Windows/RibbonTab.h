#pragma once

#include "IGuiModule.h"
#include <windows.h>
#include <string>

namespace Luwow::Gui {

class Window;
class Ribbon;

// A ribbon tab's page, a child window of its own class over the ribbon's tab control, which the ribbon places and shows.
class RibbonTab : public IRibbonTab {
public:
    RibbonTab(const RibbonTabDescriptor& descriptor, IControl* parent);
    ~RibbonTab();
    void* getNativeHandle() const override { return hPage; }

    void setTitle(const std::string& title) override;

    Window* getWindow() const { return window; }
    const std::string& getTitle() const { return title; }

private:
    static LRESULT CALLBACK Proc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);

    Window* window = nullptr;
    Ribbon* ribbon = nullptr;
    HWND hPage = nullptr;
    std::string title;
};

} // namespace Luwow::Gui
