#pragma once

#include "ControlNodes/Ribbon.h"
#include "Panel.h"
#include <windows.h>

namespace Luwow::Gui {

class Window;
class Ribbon;

// A ribbon tab's page, a child window of its own class over the ribbon's tab control, which the ribbon places and shows.
class RibbonTab final : public ControlNode::RibbonTab {
public:
    void createNative(Control* parent, size_t position) override;
    void destroyNative() override;
    void* getNativeHandle() const override { return hPage; }

private:
    void setTitle(const std::string& title) override;
    static LRESULT CALLBACK Proc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);

    Window* window = nullptr;
    Ribbon* ribbon = nullptr;
    HWND hPage = nullptr;
};

// A frame like a Panel's on a ribbon tab's page
class RibbonGroup final : public ControlNode::RibbonGroup {
public:
    void createNative(Control* parent, size_t position) override;
    void destroyNative() override { frame.destroy(); }
    void* getNativeHandle() const override { return frame.getHWND(); }
    void setBounds(int left, int top, int width, int height) override { frame.setBounds(left, top, width, height); }

private:
    // Its frame draws the title it has
    void setTitle(const std::string& title) override {
        (void)title;
        frame.retitled();
    }
    void getContentInset(int& left, int& top, int& right, int& bottom) const override {
        frame.getContentInset(left, top, right, bottom);
    }

    PanelFrame frame;
};

} // namespace Luwow::Gui
