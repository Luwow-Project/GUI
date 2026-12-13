#include "Menu.h"
#include "Mnemonic.h"

namespace Luwow::Gui {

void MenuItem::createNative(Control* parent, size_t position) {
    item = Gtk::manage(new Gtk::MenuItem(windowsMnemonicToGtk(properties.Title), true));
    activate = item->signal_activate().connect([this] { selected(); });
    insertItem(*static_cast<Menu*>(parent), position, *this);
}

// Taken out of its menu, in it or not
void MenuItem::destroyNative() {
    activate.disconnect();
    delete item;
}

void* MenuItem::getNativeHandle() const {
    return item->gobj();
}

void MenuItem::setTitle(const std::string& title) {
    item->set_label(windowsMnemonicToGtk(title));
}

} // namespace Luwow::Gui
