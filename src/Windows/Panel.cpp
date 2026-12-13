#define NOMINMAX
#include <windows.h>
#include <uxtheme.h>
#include <vssym32.h>
#include "ControlNodes/Panel.h"
#include "Window.h"
#include "SplitView.h"
#include <algorithm>
#include <stdexcept>

namespace Luwow::Gui {

namespace {

const char* const PanelClass = "LuwowPanel";

LRESULT CALLBACK FrameProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam) {
    auto* frame = (PanelFrame*)GetWindowLongPtr(hWnd, GWLP_USERDATA);
    if (!frame) return DefWindowProc(hWnd, message, wParam, lParam);
    switch (message) {
        // Its controls' notifications, which its window handles
        case WM_COMMAND:
        case WM_NOTIFY:
        case WM_CTLCOLORSTATIC:
            return SendMessage(frame->window->hWnd, message, wParam, lParam);
        case WM_PAINT: {
            PAINTSTRUCT paintStruct = {};
            HDC dc = BeginPaint(hWnd, &paintStruct);
            frame->paint(dc);
            EndPaint(hWnd, &paintStruct);
            return 0;
        }
        case WM_PRINTCLIENT:
            frame->paint((HDC)wParam);
            return 0;
        // Its frame follows its size, the split view's included
        case WM_SIZE:
            frame->resized(LOWORD(lParam), HIWORD(lParam));
            return 0;
        // Its title is grayed with it
        case WM_ENABLE:
            InvalidateRect(hWnd, NULL, TRUE);
            break;
    }
    return DefWindowProc(hWnd, message, wParam, lParam);
}

} // namespace

// PanelFrame

void PanelFrame::create(Control& parent, const std::string& title, int left, int top, int width, int height) {
    window = Window::containing(parent);
    this->title = &title;

    static bool registered = [] {
        WNDCLASSEXA panelClass = {};
        panelClass.cbSize = sizeof(WNDCLASSEXA);
        panelClass.lpfnWndProc = FrameProc;
        panelClass.hInstance = GetModuleHandle(NULL);
        panelClass.hCursor = LoadCursor(NULL, IDC_ARROW);
        panelClass.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
        panelClass.lpszClassName = PanelClass;
        return RegisterClassExA(&panelClass) != 0;
    }();
    (void)registered;

    // Tab moves into its controls, whose areas its painting leaves alone
    hPanel = CreateWindowExA(
        WS_EX_CONTROLPARENT,
        PanelClass,
        "",
        WS_VISIBLE | WS_CHILD | WS_CLIPSIBLINGS | WS_CLIPCHILDREN,
        left,
        top,
        width,
        height,
        hostOf(parent),
        NULL,
        GetModuleHandle(NULL),
        NULL
    );
    if (!hPanel) {
        throw std::runtime_error("Failed to create panel");
    }
    RECT client = {};
    GetClientRect(hPanel, &client);
    size = { client.right, client.bottom };
    SetWindowLongPtr(hPanel, GWLP_USERDATA, (LONG_PTR)this);
}

void PanelFrame::destroy() {
    if (window->isOpen()) {
        SetWindowLongPtr(hPanel, GWLP_USERDATA, 0);
        DestroyWindow(hPanel);
    }
    hPanel = nullptr;
}

void PanelFrame::retitled() {
    if (!window->isOpen()) return;
    RECT strip = {};
    GetClientRect(hPanel, &strip);
    strip.bottom = titleHeight();
    RedrawWindow(hPanel, &strip, NULL, RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN);
}

void PanelFrame::setBounds(int left, int top, int width, int height) {
    if (window->isOpen() && !inSplit) MoveWindow(hPanel, left, top, width, height, TRUE);
}

int PanelFrame::titleHeight() const {
    HDC dc = GetDC(hPanel);
    HGDIOBJ previous = SelectObject(dc, GetStockObject(SYSTEM_FONT));
    TEXTMETRICA metrics = {};
    GetTextMetricsA(dc, &metrics);
    SelectObject(dc, previous);
    ReleaseDC(hPanel, dc);
    return metrics.tmHeight;
}

void PanelFrame::paint(HDC dc) const {
    RECT client = {};
    GetClientRect(hPanel, &client);
    bool enabled = IsWindowEnabled(hPanel);
    HGDIOBJ previousFont = SelectObject(dc, GetStockObject(SYSTEM_FONT));
    TEXTMETRICA metrics = {};
    GetTextMetricsA(dc, &metrics);

    RECT text = { 8, 0, 8, metrics.tmHeight };
    if (!title->empty()) {
        DrawTextA(dc, title->c_str(), (int)title->size(), &text, DT_SINGLELINE | DT_CALCRECT | DT_NOPREFIX);
        text.right += 4;
    }
    RECT frame = { 0, metrics.tmHeight / 2, client.right, client.bottom };
    int saved = SaveDC(dc);
    if (!title->empty()) ExcludeClipRect(dc, text.left, text.top, text.right, text.bottom);
    HTHEME theme = OpenThemeData(hPanel, L"BUTTON");
    if (theme) {
        DrawThemeBackground(theme, dc, BP_GROUPBOX, enabled ? GBS_NORMAL : GBS_DISABLED, &frame, NULL);
        CloseThemeData(theme);
    } else {
        DrawEdge(dc, &frame, EDGE_ETCHED, BF_RECT);
    }
    RestoreDC(dc, saved);

    if (!title->empty()) {
        SetBkMode(dc, TRANSPARENT);
        SetTextColor(dc, GetSysColor(enabled ? COLOR_WINDOWTEXT : COLOR_GRAYTEXT));
        OffsetRect(&text, 2, 0);
        DrawTextA(dc, title->c_str(), (int)title->size(), &text, DT_SINGLELINE | DT_NOPREFIX);
    }
    SelectObject(dc, previousFont);
}

void PanelFrame::getContentInset(int& left, int& top, int& right, int& bottom) const {
    RECT client = {};
    GetClientRect(hPanel, &client);
    int line = titleHeight();
    RECT frame = { 0, line / 2, client.right, client.bottom };
    RECT content = frame;
    HTHEME theme = OpenThemeData(hPanel, L"BUTTON");
    if (theme) {
        HDC dc = GetDC(hPanel);
        GetThemeBackgroundContentRect(theme, dc, BP_GROUPBOX, GBS_NORMAL, &frame, &content);
        ReleaseDC(hPanel, dc);
        CloseThemeData(theme);
    } else {
        InflateRect(&content, -2, -2);
    }
    left = content.left;
    top = title->empty() ? (int)content.top : std::max((int)content.top, line);
    right = client.right - content.right;
    bottom = client.bottom - content.bottom;
}

void PanelFrame::resized(int width, int height) {
    int edge = 4;
    RECT right = { std::min(size.cx, (LONG)width) - edge, 0, std::max(size.cx, (LONG)width), height };
    RECT bottom = { 0, std::min(size.cy, (LONG)height) - edge, width, std::max(size.cy, (LONG)height) };
    size = { width, height };
    RedrawWindow(hPanel, &right, NULL, RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN);
    RedrawWindow(hPanel, &bottom, NULL, RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN);
}

// Panel

// A split view's panel is one of its panes
void Panel::createNative(Control* parent, size_t position) {
    auto* split = dynamic_cast<SplitView*>(parent);
    frame.inSplit = split != nullptr;
    frame.create(*parent, properties.Title, properties.Left, properties.Top, properties.Width, properties.Height);
    if (split) insertPane(*split, position, frame.getHWND());
}

void Panel::destroyNative() {
    HWND pane = frame.getHWND();
    frame.destroy();
    auto* split = dynamic_cast<SplitView*>(parent);
    if (split && split->created) removePane(*split, pane);
}

void* Panel::getNativeHandle() const {
    return frame.getHWND();
}

void Panel::setBounds(int left, int top, int width, int height) {
    frame.setBounds(left, top, width, height);
}

// Its frame draws the title it has
void Panel::setTitle(const std::string& title) {
    (void)title;
    frame.retitled();
}

void Panel::getContentInset(int& left, int& top, int& right, int& bottom) const {
    frame.getContentInset(left, top, right, bottom);
}

} // namespace Luwow::Gui
