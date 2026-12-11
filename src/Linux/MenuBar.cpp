#include "MenuBar.h"
#include "Window.h"

namespace Luwow::Gui {

// Its parent is its window, above whose controls' area it goes
void MenuBar::createNative(Control* parent, size_t position) {
    (void)position;
    menuBar = Gtk::manage(new Gtk::MenuBar());
    Gtk::Box* vbox = static_cast<Window*>(parent)->vbox;
    vbox->pack_start(*menuBar, false, false, 0);
    vbox->reorder_child(*menuBar, 0);
    menuBar->show();
}

// Its menus are gone first
void MenuBar::destroyNative() {
    delete menuBar;
}

void* MenuBar::getNativeHandle() const {
    return menuBar->gobj();
}

void insertMenu(MenuBar& bar, size_t index, Menu& menu) {
    bar.menuBar->insert(*menu.titleItem, (int)index);
    menu.titleItem->show();
}

} // namespace Luwow::Gui
