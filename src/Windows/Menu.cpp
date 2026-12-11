#include "Menu.h"
#include "MenuBar.h"
#include "Window.h"
#include <stdexcept>

namespace Luwow::Gui {

namespace {

// The menu's position in its bar, -1 if it isn't there
int positionInBar(const Menu& menu) {
    int count = GetMenuItemCount(menu.bar);
    for (int i = 0; i < count; ++i) {
        if (GetSubMenu(menu.bar, i) == menu.popup) return i;
    }
    return -1;
}

} // namespace

void Menu::createNative(Control* parent, size_t position) {
    popup = CreatePopupMenu();
    if (!popup) {
        throw std::runtime_error("Failed to create menu");
    }
    try {
        insertMenu(*static_cast<MenuBar*>(parent), position, *this);
    } catch (...) {
        DestroyMenu(popup);
        throw;
    }
}

void Menu::destroyNative() {
    if (!bar) {
        DestroyMenu(popup);
        return;
    }
    // A closed window took its menus with it
    if (!window->isOpen()) return;
    int position = positionInBar(*this);
    if (position >= 0) RemoveMenu(bar, (UINT)position, MF_BYPOSITION);
    DestroyMenu(popup);
    DrawMenuBar(window->hWnd);
}

void* Menu::getNativeHandle() const {
    return popup;
}

void Menu::setTitle(const std::string& title) {
    if (!bar || !window->isOpen()) return;
    int position = positionInBar(*this);
    if (position < 0) return;
    ModifyMenuA(bar, (UINT)position, MF_BYPOSITION | MF_POPUP | MF_STRING, (UINT_PTR)popup, title.c_str());
    DrawMenuBar(window->hWnd);
}

void insertItem(Menu& menu, size_t index, MenuItem& item) {
    if (!InsertMenuA(menu.popup, (UINT)index, MF_BYPOSITION | MF_STRING, item.id, item.properties.Title.c_str())) {
        throw std::runtime_error("Failed to add a menu item");
    }
    item.owner = menu.popup;
}

} // namespace Luwow::Gui
