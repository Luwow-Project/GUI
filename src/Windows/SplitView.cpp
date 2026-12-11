// std::min and std::max rather than the macros
#define NOMINMAX
#include <windows.h>
#include <windowsx.h>
#include "SplitView.h"
#include "Window.h"
#include <algorithm>
#include <stdexcept>

namespace Luwow::Gui {

namespace {

const char* const SplitViewClass = "LuwowSplitView";
// The divider's thickness, a sizing border's
int dividerSize() {
    return GetSystemMetrics(SM_CXSIZEFRAME) + GetSystemMetrics(SM_CXPADDEDBORDER);
}

// The split view's width, or height when it's vertical
int length(const SplitView& split) {
    RECT client = {};
    GetClientRect(split.hSplit, &client);
    return split.properties.Vertical ? client.bottom : client.right;
}

// Where the divider can be, from the first panel's minimum to the second's
void bounds(const SplitView& split, int& lowest, int& highest) {
    int available = std::max(0, length(split) - dividerSize());
    lowest = std::min(std::max(0, split.properties.MinimumFirst), available);
    highest = std::max(lowest, available - std::max(0, split.properties.MinimumSecond));
}

// Whether the point of its client area is on the divider, only between two panels
bool onDivider(const SplitView& split, POINT point) {
    if (split.panes.size() < 2) return false;
    int along = split.properties.Vertical ? point.y : point.x;
    int divider = split.getPosition();
    return along >= divider && along < divider + dividerSize();
}

// Places the panels on either side of the divider. One panel fills it.
void layout(SplitView& split) {
    if (!split.window->isOpen()) return;
    RECT client = {};
    GetClientRect(split.hSplit, &client);
    if (split.panes.size() == 1) {
        MoveWindow(split.panes[0], 0, 0, client.right, client.bottom, TRUE);
        return;
    }
    if (split.panes.size() < 2) return;
    int first = split.getPosition();
    int second = first + dividerSize();
    if (split.properties.Vertical) {
        MoveWindow(split.panes[0], 0, 0, client.right, first, TRUE);
        MoveWindow(split.panes[1], 0, second, client.right, std::max(0, (int)client.bottom - second), TRUE);
    } else {
        MoveWindow(split.panes[0], 0, 0, first, client.bottom, TRUE);
        MoveWindow(split.panes[1], second, 0, std::max(0, (int)client.right - second), client.bottom, TRUE);
    }
    if (first == split.reported) return;
    split.reported = first;
    split.positionChanged();
}

// What positionChanged runs may remove the split view, so it's called last
void dragTo(SplitView& split, POINT point) {
    int along = split.properties.Vertical ? point.y : point.x;
    int lowest = 0;
    int highest = 0;
    bounds(split, lowest, highest);
    int moved = std::clamp(along - split.grip, lowest, highest);
    if (moved == split.getPosition()) return;
    split.position = moved;
    layout(split);
}

LRESULT CALLBACK SplitProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam) {
    auto* split = (SplitView*)GetWindowLongPtr(hWnd, GWLP_USERDATA);
    if (!split) return DefWindowProc(hWnd, message, wParam, lParam);
    switch (message) {
        case WM_SIZE:
            layout(*split);
            return 0;
        case WM_SETCURSOR: {
            POINT point = {};
            GetCursorPos(&point);
            ScreenToClient(hWnd, &point);
            if ((HWND)wParam != hWnd || (split->grip < 0 && !onDivider(*split, point))) break;
            SetCursor(LoadCursor(NULL, split->properties.Vertical ? IDC_SIZENS : IDC_SIZEWE));
            return TRUE;
        }
        case WM_LBUTTONDOWN: {
            POINT point = { GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam) };
            if (!onDivider(*split, point)) break;
            split->grip = (split->properties.Vertical ? point.y : point.x) - split->getPosition();
            SetCapture(hWnd);
            return 0;
        }
        case WM_MOUSEMOVE:
            if (split->grip >= 0) dragTo(*split, { GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam) });
            return 0;
        case WM_LBUTTONUP:
            if (split->grip >= 0) ReleaseCapture();
            return 0;
        case WM_CAPTURECHANGED:
            split->grip = -1;
            return 0;
    }
    return DefWindowProc(hWnd, message, wParam, lParam);
}

} // namespace

void SplitView::createNative(Control* parent, size_t index) {
    (void)index;
    window = Window::containing(*parent);
    position = properties.DividerPosition;

    static bool registered = [] {
        WNDCLASSEXA splitClass = {};
        splitClass.cbSize = sizeof(WNDCLASSEXA);
        splitClass.lpfnWndProc = SplitProc;
        splitClass.hInstance = GetModuleHandle(NULL);
        splitClass.hCursor = LoadCursor(NULL, IDC_ARROW);
        // The divider is what's left showing between the panels
        splitClass.hbrBackground = (HBRUSH)(COLOR_BTNFACE + 1);
        splitClass.lpszClassName = SplitViewClass;
        return RegisterClassExA(&splitClass) != 0;
    }();
    (void)registered;

    hSplit = CreateWindowExA(
        WS_EX_CONTROLPARENT,
        SplitViewClass,
        "",
        WS_VISIBLE | WS_CHILD | WS_CLIPSIBLINGS | WS_CLIPCHILDREN,
        properties.Left,
        properties.Top,
        properties.Width,
        properties.Height,
        hostOf(*parent),
        NULL,
        GetModuleHandle(NULL),
        NULL
    );
    if (!hSplit) {
        throw std::runtime_error("Failed to create split view");
    }
    SetWindowLongPtr(hSplit, GWLP_USERDATA, (LONG_PTR)this);
}

void SplitView::destroyNative() {
    if (!window->isOpen()) return;
    SetWindowLongPtr(hSplit, GWLP_USERDATA, 0);
    DestroyWindow(hSplit);
}

void* SplitView::getNativeHandle() const {
    return hSplit;
}

void SplitView::setBounds(int left, int top, int width, int height) {
    if (window->isOpen()) MoveWindow(hSplit, left, top, width, height, TRUE);
}

void SplitView::setVertical(bool vertical) {
    (void)vertical;
    layout(*this);
}

void SplitView::setPosition(int position) {
    int lowest = 0;
    int highest = 0;
    bounds(*this, lowest, highest);
    this->position = position > 0 && length(*this) > 0 ? std::max(1, std::clamp(position, lowest, highest)) : position;
    layout(*this);
}

void SplitView::setMinimums(int first, int second) {
    (void)first;
    (void)second;
    layout(*this);
}

int SplitView::getPosition() const {
    int lowest = 0;
    int highest = 0;
    bounds(*this, lowest, highest);
    int available = std::max(0, length(*this) - dividerSize());
    return std::clamp(position > 0 ? position : available / 2, lowest, highest);
}

void insertPane(SplitView& split, size_t index, HWND pane) {
    index = std::min(index, split.panes.size());
    split.panes.insert(split.panes.begin() + (std::ptrdiff_t)index, pane);
    layout(split);
}

void removePane(SplitView& split, HWND pane) {
    split.panes.erase(std::remove(split.panes.begin(), split.panes.end(), pane), split.panes.end());
    layout(split);
}

} // namespace Luwow::Gui
