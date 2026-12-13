#include "Menu.h"
#include "MenuBar.h"
#include "Mnemonic.h"

namespace Luwow::Gui {

void Menu::createNative(Control* parent, size_t position) {
    popup = Gtk::manage(new Gtk::Menu());
    titleItem = Gtk::manage(new Gtk::MenuItem(windowsMnemonicToGtk(properties.Title), true));
    titleItem->set_submenu(*popup);
    insertMenu(*static_cast<MenuBar*>(parent), position, *this);
}

// Its items are gone first. The popup goes with the title it's attached to, in the bar or not.
void Menu::destroyNative() {
    delete titleItem;
}

void* Menu::getNativeHandle() const {
    return popup->gobj();
}

void Menu::setTitle(const std::string& title) {
    titleItem->set_label(windowsMnemonicToGtk(title));
}

void insertItem(Menu& menu, size_t index, MenuItem& item) {
    menu.popup->insert(*item.item, (int)index);
    item.item->show();
}

} // namespace Luwow::Gui
