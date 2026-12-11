#include "MenuBar.h"
#include "Menu.h"
#include "Window.h"
#include <stdexcept>

namespace Luwow::Gui {

std::shared_ptr<ControlNode::MenuBar> ControlNode::MenuBar::create() {
    return std::make_shared<Gui::MenuBar>();
}

void MenuBar::createNative(Control* parent, size_t position) {
    (void)position;
    window = windowOf(*parent);

    menu = CreateMenu();
    if (!menu) {
        throw std::runtime_error("Failed to create menu bar");
    }
    if (!SetMenu(window->getHWND(), menu)) {
        DestroyMenu(menu);
        throw std::runtime_error("Failed to assign menu bar to window");
    }
    DrawMenuBar(window->getHWND());
}

void MenuBar::destroyNative() {
    if (!window->isOpen()) return;
    SetMenu(window->getHWND(), NULL);
    DestroyMenu(menu);
    DrawMenuBar(window->getHWND());
}

void MenuBar::insertMenu(size_t index, Menu& added) {
    if (!InsertMenuA(menu, (UINT)index, MF_BYPOSITION | MF_POPUP | MF_STRING, (UINT_PTR)added.getPopup(), added.properties.Title.c_str())) {
        throw std::runtime_error("Failed to add a menu");
    }
    added.attach(menu, window);
    DrawMenuBar(window->getHWND());
}

} // namespace Luwow::Gui
