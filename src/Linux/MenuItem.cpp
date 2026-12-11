#include "MenuItem.h"
#include "Menu.h"
#include "Mnemonic.h"

namespace Luwow::Gui {

std::shared_ptr<ControlNode::MenuItem> ControlNode::MenuItem::create() {
    return std::make_shared<Gui::MenuItem>();
}

void MenuItem::createNative(Control* parent, size_t position) {
    item = Gtk::manage(new Gtk::MenuItem(windowsMnemonicToGtk(properties.Title), true));
    activate = item->signal_activate().connect([this] { selected(); });
    static_cast<Menu*>(parent)->insertItem(position, *this);
}

// Taken out of its menu, in it or not
void MenuItem::destroyNative() {
    activate.disconnect();
    delete item;
}

void MenuItem::setTitle(const std::string& title) {
    item->set_label(windowsMnemonicToGtk(title));
}

} // namespace Luwow::Gui
