#pragma once

#include "ControlNodes/SplitView.h"
#include <windows.h>
#include <vector>

namespace Luwow::Gui {

class Window;

// A child window of its own class, which its panels are children of.
class SplitView final : public ControlNode::SplitView {
public:
    void createNative(Control* parent, size_t position) override;
    void destroyNative() override;
    void* getNativeHandle() const override { return hSplit; }
    void setBounds(int left, int top, int width, int height) override;

    // A panel's native window, made with the split view as its parent, put in at the index among its panes
    void insertPane(size_t index, HWND pane);
    // A pane whose native window is gone, which is only compared
    void removePane(HWND pane);

private:
    // Its properties have the orientation and the minimums
    void setVertical(bool vertical) override;
    void setPosition(int position) override;
    void setMinimums(int first, int second) override;
    int getPosition() const override;

    static LRESULT CALLBACK Proc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);
    // The split view's width, or height when it's vertical
    int length() const;
    // Whether the point of its client area is on the divider
    bool onDivider(POINT point) const;
    // Where the divider can be, from the first panel's minimum to the second's
    void bounds(int& lowest, int& highest) const;
    // Places the panels on either side of the divider
    void layout();
    void dragTo(POINT point);

    Window* window = nullptr;
    HWND hSplit = nullptr;
    // In order
    std::vector<HWND> panes;
    // 0 until it's set or dragged
    int position = 0;
    // Where on the divider the drag holds it, while the user drags it
    int grip = -1;
    // Where the divider was when positionChanged last ran, -1 before it's laid out between two panels
    int reported = -1;
};

} // namespace Luwow::Gui
