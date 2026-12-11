#include "MenuBar.h"
#include "Menu.h"
#include "Window.h"

namespace Luwow::Gui {

std::shared_ptr<ControlNode::MenuBar> ControlNode::MenuBar::create() {
    return std::make_shared<Gui::MenuBar>();
}

// Its parent is its window
void MenuBar::createNative(Control* parent, size_t position) {
    (void)position;
    menuBar = Gtk::manage(new Gtk::MenuBar());
    static_cast<Window*>(parent)->setMenuBar(*menuBar);
}

// Its menus are gone first
void MenuBar::destroyNative() {
    delete menuBar;
}

void MenuBar::insertMenu(size_t index, Menu& menu) {
    Gtk::MenuItem* title = menu.getTitleItem();
    menuBar->insert(*title, (int)index);
    title->show();
}

} // namespace Luwow::Gui
