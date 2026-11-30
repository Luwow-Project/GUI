// std::min and std::max rather than the macros
#define NOMINMAX
#include <windows.h>
#include <commctrl.h>
#include "Ribbon.h"
#include "RibbonTab.h"
#include "Window.h"
#include <algorithm>
#include <stdexcept>

namespace Luwow::Gui {

namespace {

const char* const RibbonClass = "LuwowRibbon";

} // namespace

Ribbon::Ribbon(const RibbonDescriptor& descriptor, IControl* parent) : wanted(descriptor.SelectedTab - 1) {
    window = windowOf(parent);

    static bool registered = [] {
        INITCOMMONCONTROLSEX controls = { sizeof(INITCOMMONCONTROLSEX), ICC_TAB_CLASSES };
        InitCommonControlsEx(&controls);
        WNDCLASSEXA ribbonClass = {};
        ribbonClass.cbSize = sizeof(WNDCLASSEXA);
        ribbonClass.lpfnWndProc = Proc;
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
        descriptor.Left,
        descriptor.Top,
        descriptor.Width,
        descriptor.Height,
        hostOf(parent),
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

Ribbon::~Ribbon() {
    if (!window->isOpen()) return;
    SetWindowLongPtr(hRibbon, GWLP_USERDATA, 0);
    DestroyWindow(hRibbon);
}

void Ribbon::setBounds(int left, int top, int width, int height) {
    if (window->isOpen()) MoveWindow(hRibbon, left, top, width, height, TRUE);
}

// Its page goes over the tab control
void Ribbon::insertTab(size_t index, IRibbonTab* tab) {
    index = std::min(index, tabs.size());
    HWND hPage = (HWND)tab->getNativeHandle();
    const std::string& title = static_cast<RibbonTab*>(tab)->getTitle();
    TCITEMA item = {};
    item.mask = TCIF_TEXT;
    item.pszText = const_cast<char*>(title.c_str());
    SendMessageA(hTabs, TCM_INSERTITEMA, index, (LPARAM)&item);
    tabs.insert(tabs.begin() + (std::ptrdiff_t)index, { tab, hPage });
    SetWindowPos(hPage, HWND_TOP, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
    if ((int)index <= wanted && wanted < (int)tabs.size() - 1) ++wanted; // The tab selected stays selected when one goes before it.
    select();
}

void Ribbon::removeTab(IRibbonTab* tab) {
    auto found = std::find_if(tabs.begin(), tabs.end(), [tab](const auto& entry) { return entry.first == tab; });
    if (found == tabs.end()) return;
    int index = (int)(found - tabs.begin());
    tabs.erase(found);
    if (window->isOpen()) SendMessageA(hTabs, TCM_DELETEITEM, index, 0);
    if (index < wanted) --wanted;
    select();
    settle();
}

void Ribbon::setSelected(int index) {
    wanted = index;
    select();
    settle();
}

void Ribbon::settle() {
    if (!tabs.empty()) wanted = getSelected();
}

int Ribbon::getSelected() const {
    if (!window->isOpen()) return -1;
    return (int)SendMessageA(hTabs, TCM_GETCURSEL, 0, 0);
}

void Ribbon::getPageSize(int& width, int& height) const {
    RECT area = pageArea();
    width = std::max(0, (int)(area.right - area.left));
    height = std::max(0, (int)(area.bottom - area.top));
}

void Ribbon::retitle(IRibbonTab* tab, const std::string& title) {
    auto found = std::find_if(tabs.begin(), tabs.end(), [tab](const auto& entry) { return entry.first == tab; });
    if (found == tabs.end() || !window->isOpen()) return;
    TCITEMA item = {};
    item.mask = TCIF_TEXT;
    item.pszText = const_cast<char*>(title.c_str());
    SendMessageA(hTabs, TCM_SETITEMA, found - tabs.begin(), (LPARAM)&item);
    layout();
}

RECT Ribbon::pageArea() const {
    RECT area = {};
    GetClientRect(hRibbon, &area);
    SendMessageA(hTabs, TCM_ADJUSTRECT, FALSE, (LPARAM)&area);
    return area;
}

void Ribbon::select() {
    if (!window->isOpen()) return;
    if (!tabs.empty()) SendMessageA(hTabs, TCM_SETCURSEL, std::clamp(wanted, 0, (int)tabs.size() - 1), 0);
    layout();
    changed();
}

void Ribbon::layout() {
    if (!window->isOpen()) return;
    RECT client = {};
    GetClientRect(hRibbon, &client);
    MoveWindow(hTabs, 0, 0, client.right, client.bottom, TRUE);
    RECT area = pageArea();
    int selected = getSelected();
    for (size_t i = 0; i < tabs.size(); ++i) {
        HWND hPage = tabs[i].second;
        MoveWindow(hPage, area.left, area.top, std::max(0, (int)(area.right - area.left)), std::max(0, (int)(area.bottom - area.top)), TRUE);
        ShowWindow(hPage, (int)i == selected ? SW_SHOWNA : SW_HIDE);
    }
}

void Ribbon::changed() {
    int selected = getSelected();
    if (selected == reported) return;
    reported = selected;
    std::function<void()> handler = onSelectionChanged;
    if (handler) handler();
}

LRESULT CALLBACK Ribbon::Proc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam) {
    auto* ribbon = (Ribbon*)GetWindowLongPtr(hWnd, GWLP_USERDATA);
    if (!ribbon) return DefWindowProc(hWnd, message, wParam, lParam);
    switch (message) {
        case WM_SIZE: {
            ribbon->layout();
            std::function<void()> handler = ribbon->onResized;
            if (handler) handler();
            return 0;
        }
        // The user picked a tab
        case WM_NOTIFY: {
            auto* header = reinterpret_cast<NMHDR*>(lParam);
            if (header->hwndFrom != ribbon->hTabs) break;
            if (header->code == TCN_SELCHANGE) {
                ribbon->wanted = ribbon->getSelected();
                ribbon->layout();
                ribbon->changed();
            }
            return 0;
        }
    }
    return DefWindowProc(hWnd, message, wParam, lParam);
}

} // namespace Luwow::Gui
