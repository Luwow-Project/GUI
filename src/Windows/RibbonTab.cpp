#include <windows.h>
#include "Ribbon.h"
#include "Window.h"
#include <stdexcept>

namespace Luwow::Gui {

namespace {

const char* const PageClass = "LuwowRibbonPage";

LRESULT CALLBACK PageProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam) {
    auto* tab = (RibbonTab*)GetWindowLongPtr(hWnd, GWLP_USERDATA);
    if (!tab) return DefWindowProc(hWnd, message, wParam, lParam);
    switch (message) {
        case WM_COMMAND:
        case WM_NOTIFY:
        case WM_CTLCOLORSTATIC:
            return SendMessage(tab->window->hWnd, message, wParam, lParam);
    }
    return DefWindowProc(hWnd, message, wParam, lParam);
}

} // namespace

// RibbonTab

// Hidden until the ribbon shows it, as its selected tab's page
void RibbonTab::createNative(Control* parent, size_t position) {
    ribbon = static_cast<Ribbon*>(parent);
    window = Window::containing(*parent);

    static bool registered = [] {
        WNDCLASSEXA pageClass = {};
        pageClass.cbSize = sizeof(WNDCLASSEXA);
        pageClass.lpfnWndProc = PageProc;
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
    insertTab(*ribbon, position, *this);
}

void RibbonTab::destroyNative() {
    if (window->isOpen()) {
        SetWindowLongPtr(hPage, GWLP_USERDATA, 0);
        DestroyWindow(hPage);
    }
    if (ribbon->created) removeTab(*ribbon, *this);
}

void* RibbonTab::getNativeHandle() const {
    return hPage;
}

void RibbonTab::setTitle(const std::string& title) {
    (void)title;
    retitle(*ribbon, *this);
}

// RibbonGroup

// Its tab places it
void RibbonGroup::createNative(Control* parent, size_t position) {
    (void)position;
    frame.create(*parent, properties.Title, 0, 0, 0, 0);
}

void RibbonGroup::destroyNative() {
    frame.destroy();
}

void* RibbonGroup::getNativeHandle() const {
    return frame.getHWND();
}

void RibbonGroup::setBounds(int left, int top, int width, int height) {
    frame.setBounds(left, top, width, height);
}

void RibbonGroup::setTitle(const std::string& title) {
    (void)title;
    frame.retitled();
}

void RibbonGroup::getContentInset(int& left, int& top, int& right, int& bottom) const {
    frame.getContentInset(left, top, right, bottom);
}

} // namespace Luwow::Gui
