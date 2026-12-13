#include "MenuBar.h"
#include "Window.h"
#include <stdexcept>

namespace Luwow::Gui {

void MenuBar::createNative(Control* parent, size_t position) {
    (void)position;
    window = Window::containing(*parent);

    menu = CreateMenu();
    if (!menu) {
        throw std::runtime_error("Failed to create menu bar");
    }
    if (!SetMenu(window->hWnd, menu)) {
        DestroyMenu(menu);
        throw std::runtime_error("Failed to assign menu bar to window");
    }
    DrawMenuBar(window->hWnd);
}

void MenuBar::destroyNative() {
    if (!window->isOpen()) return;
    SetMenu(window->hWnd, NULL);
    DestroyMenu(menu);
    DrawMenuBar(window->hWnd);
}

void* MenuBar::getNativeHandle() const {
    return menu;
}

void insertMenu(MenuBar& bar, size_t index, Menu& added) {
    if (!InsertMenuA(bar.menu, (UINT)index, MF_BYPOSITION | MF_POPUP | MF_STRING, (UINT_PTR)added.popup, added.properties.Title.c_str())) {
        throw std::runtime_error("Failed to add a menu");
    }
    added.bar = bar.menu;
    added.window = bar.window;
    DrawMenuBar(bar.window->hWnd);
}

} // namespace Luwow::Gui
