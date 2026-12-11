#include <windows.h>
#include "RibbonTab.h"
#include "Ribbon.h"
#include "Window.h"
#include <stdexcept>

namespace Luwow::Gui {

namespace {

const char* const PageClass = "LuwowRibbonPage";

} // namespace

// RibbonTab

std::shared_ptr<ControlNode::RibbonTab> ControlNode::RibbonTab::create() {
    return std::make_shared<Gui::RibbonTab>();
}

// Hidden until the ribbon shows it, as its selected tab's page
void RibbonTab::createNative(Control* parent, size_t position) {
    ribbon = static_cast<Ribbon*>(parent);
    window = windowOf(*parent);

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
    ribbon->insertTab(position, *this);
}

void RibbonTab::destroyNative() {
    if (window->isOpen()) {
        SetWindowLongPtr(hPage, GWLP_USERDATA, 0);
        DestroyWindow(hPage);
    }
    if (ribbon->created) ribbon->removeTab(*this);
}

void RibbonTab::setTitle(const std::string& title) {
    (void)title;
    ribbon->retitle(*this);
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

// RibbonGroup

std::shared_ptr<ControlNode::RibbonGroup> ControlNode::RibbonGroup::create() {
    return std::make_shared<Gui::RibbonGroup>();
}

// Its tab places it
void RibbonGroup::createNative(Control* parent, size_t position) {
    (void)position;
    frame.create(*parent, properties.Title, 0, 0, 0, 0);
}

} // namespace Luwow::Gui
