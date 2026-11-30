#pragma once

#include "IGuiModule.h"
#include <windows.h>
#include <utility>
#include <vector>

namespace Luwow::Gui {

class Window;

// A child window of its own class, which its panels are children of.
class SplitView : public ISplitView {
public:
    SplitView(const SplitViewDescriptor& descriptor, IControl* parent);
    ~SplitView();
    void* getNativeHandle() const override { return hSplit; }

    void setVertical(bool vertical) override;
    void setPosition(int position) override;
    void setMinimums(int first, int second) override;
    int getPosition() const override;
    void setBounds(int left, int top, int width, int height) override;
    void insertPane(size_t index, IPanel* pane) override;
    void removePane(IPanel* pane) override;

    Window* getWindow() const { return window; }

private:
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
    // In order, with their windows
    std::vector<std::pair<IPanel*, HWND>> panes;
    bool vertical = false;
    // 0 until it's set or dragged
    int position = 0;
    // Where on the divider the drag holds it, while the user drags it
    int grip = -1;
    int minimumFirst = 0;
    int minimumSecond = 0;
    // Where the divider was when onPositionChanged last ran, -1 before it's laid out between two panels
    int reported = -1;
};

} // namespace Luwow::Gui
