#define NOMINMAX
#include <windows.h>
#include <uxtheme.h>
#include <vssym32.h>
#include "Panel.h"
#include "Window.h"
#include "SplitView.h"
#include "Ribbon.h"
#include "RibbonTab.h"
#include <algorithm>
#include <stdexcept>

namespace Luwow::Gui {

namespace {

const char* const PanelClass = "LuwowPanel";

} // namespace

Window* windowOf(IControl* parent) {
    if (auto* window = dynamic_cast<Window*>(parent)) return window;
    if (auto* panel = dynamic_cast<Panel*>(parent)) return panel->getWindow();
    if (auto* split = dynamic_cast<SplitView*>(parent)) return split->getWindow();
    if (auto* ribbon = dynamic_cast<Ribbon*>(parent)) return ribbon->getWindow();
    if (auto* tab = dynamic_cast<RibbonTab*>(parent)) return tab->getWindow();
    throw std::runtime_error("A control's parent must be a Window, a Panel, a SplitView, a Ribbon or a ribbon tab");
}

HWND hostOf(IControl* parent) {
    return (HWND)parent->getNativeHandle();
}

Panel::Panel(const PanelDescriptor& descriptor, IControl* parent) : title(descriptor.Title) {
    window = windowOf(parent);
    inSplit = dynamic_cast<SplitView*>(parent) != nullptr;

    static bool registered = [] {
        WNDCLASSEXA panelClass = {};
        panelClass.cbSize = sizeof(WNDCLASSEXA);
        panelClass.lpfnWndProc = Proc;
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
        descriptor.Left,
        descriptor.Top,
        descriptor.Width,
        descriptor.Height,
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

Panel::~Panel() {
    if (!window->isOpen()) return;
    SetWindowLongPtr(hPanel, GWLP_USERDATA, 0);
    DestroyWindow(hPanel);
}

// The strip its title is in is drawn again
void Panel::setTitle(const std::string& title) {
    this->title = title;
    if (!window->isOpen()) return;
    RECT strip = {};
    GetClientRect(hPanel, &strip);
    strip.bottom = titleHeight();
    RedrawWindow(hPanel, &strip, NULL, RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN);
}

void Panel::setBounds(int left, int top, int width, int height) {
    if (window->isOpen() && !inSplit) MoveWindow(hPanel, left, top, width, height, TRUE);
}

int Panel::titleHeight() const {
    HDC dc = GetDC(hPanel);
    HGDIOBJ previous = SelectObject(dc, GetStockObject(SYSTEM_FONT));
    TEXTMETRICA metrics = {};
    GetTextMetricsA(dc, &metrics);
    SelectObject(dc, previous);
    ReleaseDC(hPanel, dc);
    return metrics.tmHeight;
}

void Panel::paint(HDC dc) const {
    RECT client = {};
    GetClientRect(hPanel, &client);
    bool enabled = IsWindowEnabled(hPanel);
    HGDIOBJ previousFont = SelectObject(dc, GetStockObject(SYSTEM_FONT));
    TEXTMETRICA metrics = {};
    GetTextMetricsA(dc, &metrics);

    RECT text = { 8, 0, 8, metrics.tmHeight };
    if (!title.empty()) {
        DrawTextA(dc, title.c_str(), (int)title.size(), &text, DT_SINGLELINE | DT_CALCRECT | DT_NOPREFIX);
        text.right += 4;
    }
    RECT frame = { 0, metrics.tmHeight / 2, client.right, client.bottom };
    int saved = SaveDC(dc);
    if (!title.empty()) ExcludeClipRect(dc, text.left, text.top, text.right, text.bottom);
    HTHEME theme = OpenThemeData(hPanel, L"BUTTON");
    if (theme) {
        DrawThemeBackground(theme, dc, BP_GROUPBOX, enabled ? GBS_NORMAL : GBS_DISABLED, &frame, NULL);
        CloseThemeData(theme);
    } else {
        DrawEdge(dc, &frame, EDGE_ETCHED, BF_RECT);
    }
    RestoreDC(dc, saved);

    if (!title.empty()) {
        SetBkMode(dc, TRANSPARENT);
        SetTextColor(dc, GetSysColor(enabled ? COLOR_WINDOWTEXT : COLOR_GRAYTEXT));
        OffsetRect(&text, 2, 0);
        DrawTextA(dc, title.c_str(), (int)title.size(), &text, DT_SINGLELINE | DT_NOPREFIX);
    }
    SelectObject(dc, previousFont);
}

void Panel::getContentInset(int& left, int& top, int& right, int& bottom) const {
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
    top = title.empty() ? (int)content.top : std::max((int)content.top, line);
    right = client.right - content.right;
    bottom = client.bottom - content.bottom;
}

void Panel::resized(int width, int height) {
    int edge = 4;
    RECT right = { std::min(size.cx, (LONG)width) - edge, 0, std::max(size.cx, (LONG)width), height };
    RECT bottom = { 0, std::min(size.cy, (LONG)height) - edge, width, std::max(size.cy, (LONG)height) };
    size = { width, height };
    RedrawWindow(hPanel, &right, NULL, RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN);
    RedrawWindow(hPanel, &bottom, NULL, RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN);
}

LRESULT CALLBACK Panel::Proc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam) {
    auto* panel = (Panel*)GetWindowLongPtr(hWnd, GWLP_USERDATA);
    if (!panel) return DefWindowProc(hWnd, message, wParam, lParam);
    switch (message) {
        // Its controls' notifications, which its window handles
        case WM_COMMAND:
        case WM_NOTIFY:
        case WM_CTLCOLORSTATIC:
            return SendMessage(panel->window->getHWND(), message, wParam, lParam);
        case WM_PAINT: {
            PAINTSTRUCT paintStruct = {};
            HDC dc = BeginPaint(hWnd, &paintStruct);
            panel->paint(dc);
            EndPaint(hWnd, &paintStruct);
            return 0;
        }
        case WM_PRINTCLIENT:
            panel->paint((HDC)wParam);
            return 0;
        // Its frame follows its size, the split view's included
        case WM_SIZE:
            panel->resized(LOWORD(lParam), HIWORD(lParam));
            return 0;
        // Its title is grayed with it
        case WM_ENABLE:
            InvalidateRect(hWnd, NULL, TRUE);
            break;
    }
    return DefWindowProc(hWnd, message, wParam, lParam);
}

} // namespace Luwow::Gui
