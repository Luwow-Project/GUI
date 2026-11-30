#include <windows.h>
#include "RibbonTab.h"
#include "Ribbon.h"
#include "Window.h"
#include <stdexcept>

namespace Luwow::Gui {

namespace {

const char* const PageClass = "LuwowRibbonPage";

} // namespace

// Hidden until the ribbon shows it, as its selected tab's page
RibbonTab::RibbonTab(const RibbonTabDescriptor& descriptor, IControl* parent) : title(descriptor.Title) {
    ribbon = dynamic_cast<Ribbon*>(parent);
    if (!ribbon) throw std::runtime_error("A ribbon tab's parent must be a Ribbon");
    window = ribbon->getWindow();

    static bool registered = [] {
        WNDCLASSEXA pageClass = {};
        pageClass.cbSize = sizeof(WNDCLASSEXA);
        pageClass.lpfnWndProc = Proc;
        pageClass.hInstance = GetModuleHandle(NULL);
        pageClass.hCursor = LoadCursor(NULL, IDC_ARROW);
        pageClass.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
        pageClass.lpszClassName = PageClass;
        return RegisterClassExA(&pageClass) != 0;
    }();
    (void)registered;

    hPage = CreateWindowExA(
        WS_EX_CONTROLPARENT,
        PageClass,
        "",
        WS_CHILD | WS_CLIPSIBLINGS | WS_CLIPCHILDREN,
        0,
        0,
        0,
        0,
        (HWND)ribbon->getNativeHandle(),
        NULL,
        GetModuleHandle(NULL),
        NULL
    );
    if (!hPage) {
        throw std::runtime_error("Failed to create ribbon tab");
    }
    SetWindowLongPtr(hPage, GWLP_USERDATA, (LONG_PTR)this);
}

RibbonTab::~RibbonTab() {
    if (!window->isOpen()) return;
    SetWindowLongPtr(hPage, GWLP_USERDATA, 0);
    DestroyWindow(hPage);
}

void RibbonTab::setTitle(const std::string& title) {
    this->title = title;
    ribbon->retitle(this, title);
}

LRESULT CALLBACK RibbonTab::Proc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam) {
    auto* tab = (RibbonTab*)GetWindowLongPtr(hWnd, GWLP_USERDATA);
    if (!tab) return DefWindowProc(hWnd, message, wParam, lParam);
    switch (message) {
        case WM_COMMAND:
        case WM_NOTIFY:
        case WM_CTLCOLORSTATIC:
            return SendMessage(tab->window->getHWND(), message, wParam, lParam);
    }
    return DefWindowProc(hWnd, message, wParam, lParam);
}

} // namespace Luwow::Gui
