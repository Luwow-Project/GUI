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

} // namespace

std::shared_ptr<ControlNode::SplitView> ControlNode::SplitView::create() {
    return std::make_shared<Gui::SplitView>();
}

void SplitView::createNative(Control* parent, size_t index) {
    (void)index;
    window = windowOf(*parent);
    position = properties.DividerPosition;

    static bool registered = [] {
        WNDCLASSEXA splitClass = {};
        splitClass.cbSize = sizeof(WNDCLASSEXA);
        splitClass.lpfnWndProc = Proc;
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

void SplitView::setVertical(bool vertical) {
    (void)vertical;
    layout();
}

void SplitView::setPosition(int position) {
    int lowest = 0;
    int highest = 0;
    bounds(lowest, highest);
    this->position = position > 0 && length() > 0 ? std::max(1, std::clamp(position, lowest, highest)) : position;
    layout();
}

void SplitView::setMinimums(int first, int second) {
    (void)first;
    (void)second;
    layout();
}

int SplitView::getPosition() const {
    int lowest = 0;
    int highest = 0;
    bounds(lowest, highest);
    int available = std::max(0, length() - dividerSize());
    return std::clamp(position > 0 ? position : available / 2, lowest, highest);
}

void SplitView::bounds(int& lowest, int& highest) const {
    int available = std::max(0, length() - dividerSize());
    lowest = std::min(std::max(0, properties.MinimumFirst), available);
    highest = std::max(lowest, available - std::max(0, properties.MinimumSecond));
}

void SplitView::setBounds(int left, int top, int width, int height) {
    if (window->isOpen()) MoveWindow(hSplit, left, top, width, height, TRUE);
}

void SplitView::insertPane(size_t index, HWND pane) {
    index = std::min(index, panes.size());
    panes.insert(panes.begin() + (std::ptrdiff_t)index, pane);
    layout();
}

void SplitView::removePane(HWND pane) {
    panes.erase(std::remove(panes.begin(), panes.end(), pane), panes.end());
    layout();
}

int SplitView::length() const {
    RECT client = {};
    GetClientRect(hSplit, &client);
    return properties.Vertical ? client.bottom : client.right;
}

// Only between two panels
bool SplitView::onDivider(POINT point) const {
    if (panes.size() < 2) return false;
    int along = properties.Vertical ? point.y : point.x;
    int divider = getPosition();
    return along >= divider && along < divider + dividerSize();
}

// One panel fills it
void SplitView::layout() {
    if (!window->isOpen()) return;
    RECT client = {};
    GetClientRect(hSplit, &client);
    if (panes.size() == 1) {
        MoveWindow(panes[0], 0, 0, client.right, client.bottom, TRUE);
        return;
    }
    if (panes.size() < 2) return;
    int first = getPosition();
    int second = first + dividerSize();
    if (properties.Vertical) {
        MoveWindow(panes[0], 0, 0, client.right, first, TRUE);
        MoveWindow(panes[1], 0, second, client.right, std::max(0, (int)client.bottom - second), TRUE);
    } else {
        MoveWindow(panes[0], 0, 0, first, client.bottom, TRUE);
        MoveWindow(panes[1], second, 0, std::max(0, (int)client.right - second), client.bottom, TRUE);
    }
    if (first == reported) return;
    reported = first;
    positionChanged();
}

// What positionChanged runs may remove the split view, so it's called last
void SplitView::dragTo(POINT point) {
    int along = properties.Vertical ? point.y : point.x;
    int lowest = 0;
    int highest = 0;
    bounds(lowest, highest);
    int moved = std::clamp(along - grip, lowest, highest);
    if (moved == getPosition()) return;
    position = moved;
    layout();
}

LRESULT CALLBACK SplitView::Proc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam) {
    auto* split = (SplitView*)GetWindowLongPtr(hWnd, GWLP_USERDATA);
    if (!split) return DefWindowProc(hWnd, message, wParam, lParam);
    switch (message) {
        case WM_SIZE:
            split->layout();
            return 0;
        case WM_SETCURSOR: {
            POINT point = {};
            GetCursorPos(&point);
            ScreenToClient(hWnd, &point);
            if ((HWND)wParam != hWnd || (split->grip < 0 && !split->onDivider(point))) break;
            SetCursor(LoadCursor(NULL, split->properties.Vertical ? IDC_SIZENS : IDC_SIZEWE));
            return TRUE;
        }
        case WM_LBUTTONDOWN: {
            POINT point = { GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam) };
            if (!split->onDivider(point)) break;
            split->grip = (split->properties.Vertical ? point.y : point.x) - split->getPosition();
            SetCapture(hWnd);
            return 0;
        }
        case WM_MOUSEMOVE:
            if (split->grip >= 0) split->dragTo({ GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam) });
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

} // namespace Luwow::Gui
