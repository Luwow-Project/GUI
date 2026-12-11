#include "Menu.h"
#include "MenuBar.h"
#include "MenuItem.h"
#include "Mnemonic.h"

namespace Luwow::Gui {

std::shared_ptr<ControlNode::Menu> ControlNode::Menu::create() {
    return std::make_shared<Gui::Menu>();
}

void Menu::createNative(Control* parent, size_t position) {
    popup = Gtk::manage(new Gtk::Menu());
    titleItem = Gtk::manage(new Gtk::MenuItem(windowsMnemonicToGtk(properties.Title), true));
    titleItem->set_submenu(*popup);
    static_cast<MenuBar*>(parent)->insertMenu(position, *this);
}

// Its items are gone first. The popup goes with the title it's attached to, in the bar or not.
void Menu::destroyNative() {
    delete titleItem;
}

void Menu::setTitle(const std::string& title) {
    titleItem->set_label(windowsMnemonicToGtk(title));
}

void Menu::insertItem(size_t index, MenuItem& item) {
    Gtk::MenuItem* widget = item.getWidget();
    popup->insert(*widget, (int)index);
    widget->show();
}

} // namespace Luwow::Gui
