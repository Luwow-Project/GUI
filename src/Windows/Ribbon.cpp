// std::min and std::max rather than the macros
#define NOMINMAX
#include <windows.h>
#include <commctrl.h>
#include "Ribbon.h"
#include "Window.h"
#include <algorithm>
#include <stdexcept>

namespace Luwow::Gui {

namespace {

const char* const RibbonClass = "LuwowRibbon";

// The area below the tabs, from its client area's top left
RECT pageArea(const Ribbon& ribbon) {
    RECT area = {};
    GetClientRect(ribbon.hRibbon, &area);
    SendMessageA(ribbon.hTabs, TCM_ADJUSTRECT, FALSE, (LPARAM)&area);
    return area;
}

// Sizes the tab control and the pages, showing the selected one's
void layout(Ribbon& ribbon) {
    if (!ribbon.window->isOpen()) return;
    RECT client = {};
    GetClientRect(ribbon.hRibbon, &client);
    MoveWindow(ribbon.hTabs, 0, 0, client.right, client.bottom, TRUE);
    RECT area = pageArea(ribbon);
    int selected = ribbon.getSelected();
    for (size_t i = 0; i < ribbon.tabs.size(); ++i) {
        HWND hPage = (HWND)ribbon.tabs[i]->getNativeHandle();
        MoveWindow(hPage, area.left, area.top, std::max(0, (int)(area.right - area.left)), std::max(0, (int)(area.bottom - area.top)), TRUE);
        ShowWindow(hPage, (int)i == selected ? SW_SHOWNA : SW_HIDE);
    }
}

// Runs selectionChanged when the tab selected isn't the one it last ran for
void changed(Ribbon& ribbon) {
    int selected = ribbon.getSelected();
    if (selected == ribbon.reported) return;
    ribbon.reported = selected;
    ribbon.selectionChanged();
}

// Selects the tab wanted, kept within its tabs
void select(Ribbon& ribbon) {
    if (!ribbon.window->isOpen()) return;
    if (!ribbon.tabs.empty()) SendMessageA(ribbon.hTabs, TCM_SETCURSEL, std::clamp(ribbon.wanted, 0, (int)ribbon.tabs.size() - 1), 0);
    layout(ribbon);
    changed(ribbon);
}

// The tab wanted becomes the one selected, once its tabs are first put in, so a tab put in later where a tab past its
// last was wanted isn't selected
void settle(Ribbon& ribbon) {
    if (!ribbon.tabs.empty()) ribbon.wanted = ribbon.getSelected();
}

LRESULT CALLBACK RibbonProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam) {
    auto* ribbon = (Ribbon*)GetWindowLongPtr(hWnd, GWLP_USERDATA);
    if (!ribbon) return DefWindowProc(hWnd, message, wParam, lParam);
    switch (message) {
        case WM_SIZE: {
            layout(*ribbon);
            ribbon->resized();
            return 0;
        }
        // The user picked a tab
        case WM_NOTIFY: {
            auto* header = reinterpret_cast<NMHDR*>(lParam);
            if (header->hwndFrom != ribbon->hTabs) break;
            if (header->code == TCN_SELCHANGE) {
                ribbon->wanted = ribbon->getSelected();
                layout(*ribbon);
                changed(*ribbon);
            }
            return 0;
        }
    }
    return DefWindowProc(hWnd, message, wParam, lParam);
}

} // namespace

void Ribbon::createNative(Control* parent, size_t position) {
    (void)position;
    window = Window::containing(*parent);
    wanted = properties.SelectedTab - 1;

    static bool registered = [] {
        INITCOMMONCONTROLSEX controls = { sizeof(INITCOMMONCONTROLSEX), ICC_TAB_CLASSES };
        InitCommonControlsEx(&controls);
        WNDCLASSEXA ribbonClass = {};
        ribbonClass.cbSize = sizeof(WNDCLASSEXA);
        ribbonClass.lpfnWndProc = RibbonProc;
        ribbonClass.hInstance = GetModuleHandle(NULL);
        ribbonClass.hCursor = LoadCursor(NULL, IDC_ARROW);
        ribbonClass.hbrBackground = (HBRUSH)(COLOR_BTNFACE + 1);
        ribbonClass.lpszClassName = RibbonClass;
        return RegisterClassExA(&ribbonClass) != 0;
    }();
    (void)registered;

    // Tab moves into its pages' controls
    hRibbon = CreateWindowExA(
        WS_EX_CONTROLPARENT,
        RibbonClass,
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
    if (!hRibbon) {
        throw std::runtime_error("Failed to create ribbon");
    }
    RECT client = {};
    GetClientRect(hRibbon, &client);
    hTabs = CreateWindowExA(
        0,
        WC_TABCONTROLA,
        "",
        WS_TABSTOP | WS_VISIBLE | WS_CHILD | WS_CLIPSIBLINGS,
        0,
        0,
        client.right,
        client.bottom,
        hRibbon,
        NULL,
        GetModuleHandle(NULL),
        NULL
    );
    if (!hTabs) {
        DestroyWindow(hRibbon);
        throw std::runtime_error("Failed to create ribbon");
    }
    SetWindowLongPtr(hRibbon, GWLP_USERDATA, (LONG_PTR)this);
}

void Ribbon::destroyNative() {
    if (!window->isOpen()) return;
    SetWindowLongPtr(hRibbon, GWLP_USERDATA, 0);
    DestroyWindow(hRibbon);
}

void* Ribbon::getNativeHandle() const {
    return hRibbon;
}

void Ribbon::setBounds(int left, int top, int width, int height) {
    if (window->isOpen()) MoveWindow(hRibbon, left, top, width, height, TRUE);
}

void Ribbon::setSelected(int index) {
    wanted = index;
    select(*this);
    settle(*this);
}

int Ribbon::getSelected() const {
    if (!window->isOpen()) return -1;
    return (int)SendMessageA(hTabs, TCM_GETCURSEL, 0, 0);
}

void Ribbon::getPageSize(int& width, int& height) const {
    RECT area = pageArea(*this);
    width = std::max(0, (int)(area.right - area.left));
    height = std::max(0, (int)(area.bottom - area.top));
}

// Its page goes over the tab control
void insertTab(Ribbon& ribbon, size_t index, RibbonTab& tab) {
    index = std::min(index, ribbon.tabs.size());
    HWND hPage = (HWND)tab.getNativeHandle();
    TCITEMA item = {};
    item.mask = TCIF_TEXT;
    item.pszText = const_cast<char*>(tab.properties.Title.c_str());
    SendMessageA(ribbon.hTabs, TCM_INSERTITEMA, index, (LPARAM)&item);
    ribbon.tabs.insert(ribbon.tabs.begin() + (std::ptrdiff_t)index, &tab);
    SetWindowPos(hPage, HWND_TOP, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
    // The tab selected stays selected when one goes before it.
    if ((int)index <= ribbon.wanted && ribbon.wanted < (int)ribbon.tabs.size() - 1) ++ribbon.wanted;
    select(ribbon);
}

void removeTab(Ribbon& ribbon, RibbonTab& tab) {
    auto found = std::find(ribbon.tabs.begin(), ribbon.tabs.end(), &tab);
    if (found == ribbon.tabs.end()) return;
    int index = (int)(found - ribbon.tabs.begin());
    ribbon.tabs.erase(found);
    if (ribbon.window->isOpen()) SendMessageA(ribbon.hTabs, TCM_DELETEITEM, index, 0);
    if (index < ribbon.wanted) --ribbon.wanted;
    select(ribbon);
    settle(ribbon);
}

void retitle(Ribbon& ribbon, RibbonTab& tab) {
    auto found = std::find(ribbon.tabs.begin(), ribbon.tabs.end(), &tab);
    if (found == ribbon.tabs.end() || !ribbon.window->isOpen()) return;
    TCITEMA item = {};
    item.mask = TCIF_TEXT;
    item.pszText = const_cast<char*>(tab.properties.Title.c_str());
    SendMessageA(ribbon.hTabs, TCM_SETITEMA, found - ribbon.tabs.begin(), (LPARAM)&item);
    layout(ribbon);
}

} // namespace Luwow::Gui
