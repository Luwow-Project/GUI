#pragma once

#include "ControlNodes/Panel.h"
#include <windows.h>
#include <string>

namespace Luwow::Gui {

class Window;

// A Panel's or a RibbonGroup's native frame: a child window of its own class, which their controls are children of,
// drawing a group box's frame and its title itself.
class PanelFrame {
public:
    // In parent's native window at the bounds, drawing title, its owner's, which it keeps pointing to
    void create(Control& parent, const std::string& title, int left, int top, int width, int height);
    void destroy();
    HWND getHWND() const { return hPanel; }
    // Its owner's title changed, so the strip it's in is drawn again
    void retitled();
    void setBounds(int left, int top, int width, int height);
    // How far in from each of its edges the inside of its frame is, its title included at the top, in pixels
    void getContentInset(int& left, int& top, int& right, int& bottom) const;

    // One of a split view's panes, which the split view places
    bool inSplit = false;

private:
    static LRESULT CALLBACK Proc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);
    // The height of its title's line, which its frame's top line is halfway down
    int titleHeight() const;
    void paint(HDC dc) const;
    void resized(int width, int height);

    Window* window = nullptr;
    HWND hPanel = nullptr;
    const std::string* title = nullptr;
    // Its client area's size when it was last resized
    SIZE size = {};
};

class Panel final : public ControlNode::Panel {
public:
    void createNative(Control* parent, size_t position) override;
    void destroyNative() override;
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
