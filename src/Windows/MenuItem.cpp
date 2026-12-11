#include "MenuItem.h"
#include "Menu.h"
#include "Window.h"
#include <stdexcept>

namespace Luwow::Gui {

std::shared_ptr<ControlNode::MenuItem> ControlNode::MenuItem::create() {
    return std::make_shared<Gui::MenuItem>();
}

void MenuItem::createNative(Control* parent, size_t position) {
    window = windowOf(*parent);
    id = window->registerControl(*this, notified);
    try {
        static_cast<Menu*>(parent)->insertItem(position, *this);
    } catch (...) {
        window->unregisterControl(id);
        throw;
    }
}

void MenuItem::destroyNative() {
    window->unregisterControl(id);
    if (owner && window->isOpen()) DeleteMenu(owner, id, MF_BYCOMMAND);
}

void MenuItem::setTitle(const std::string& title) {
    if (owner && window->isOpen()) ModifyMenuA(owner, id, MF_BYCOMMAND | MF_STRING, id, title.c_str());
}

void MenuItem::notified(Control& control, UINT code) {
    if (code == BN_CLICKED) static_cast<MenuItem&>(control).selected();
}

} // namespace Luwow::Gui
