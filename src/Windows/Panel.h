#pragma once

#include "IGuiModule.h"
#include <windows.h>
#include <string>

namespace Luwow::Gui {

class Window;

// A child window of its own class, which its controls are children of, drawing a group box's frame and its title itself.
class Panel : public IPanel {
public:
    Panel(const PanelDescriptor& descriptor, IControl* parent);
    ~Panel();
    void* getNativeHandle() const override { return hPanel; }

    void setTitle(const std::string& title) override;
    void setBounds(int left, int top, int width, int height) override;
    void getContentInset(int& left, int& top, int& right, int& bottom) const override;

    Window* getWindow() const { return window; }

private:
    static LRESULT CALLBACK Proc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);
    // The height of its title's line, which its frame's top line is halfway down
    int titleHeight() const;
    void paint(HDC dc) const;
    void resized(int width, int height);

    Window* window = nullptr;
    HWND hPanel = nullptr;
    std::string title;
    // Its client area's size when it was last resized
    SIZE size = {};
    // One of a split view's panes, which the split view places
    bool inSplit = false;
};

} // namespace Luwow::Gui
