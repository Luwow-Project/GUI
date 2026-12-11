#include "Menu.h"
#include "Window.h"
#include <stdexcept>

namespace Luwow::Gui {

namespace {

void notified(Control& control, UINT code) {
    if (code == BN_CLICKED) static_cast<MenuItem&>(control).selected();
}

} // namespace

void MenuItem::createNative(Control* parent, size_t position) {
    window = Window::containing(*parent);
    id = window->registerControl(*this, notified);
    try {
        insertItem(*static_cast<Menu*>(parent), position, *this);
    } catch (...) {
        window->unregisterControl(id);
        throw;
    }
}

void MenuItem::destroyNative() {
    window->unregisterControl(id);
    if (owner && window->isOpen()) DeleteMenu(owner, id, MF_BYCOMMAND);
}

void* MenuItem::getNativeHandle() const {
    return owner;
}

void MenuItem::setTitle(const std::string& title) {
    if (owner && window->isOpen()) ModifyMenuA(owner, id, MF_BYCOMMAND | MF_STRING, id, title.c_str());
}

} // namespace Luwow::Gui
