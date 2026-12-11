#pragma once

#include "ControlNodes/Menu.h"

#include <gtkmm/menu.h>
#include <gtkmm/menuitem.h>

namespace Luwow::Gui {

class MenuItem;

// A menu of a menu bar: the title in the bar, and the popup of items it opens
class Menu final : public ControlNode::Menu {
public:
    void createNative(Control* parent, size_t position) override;
    void destroyNative() override;
    void* getNativeHandle() const override { return popup->gobj(); }

    Gtk::MenuItem* getTitleItem() const { return titleItem; }
    // An item whose widget was made, put in at the index among its items
    void insertItem(size_t index, MenuItem& item);

private:
    void setTitle(const std::string& title) override;

    Gtk::MenuItem* titleItem = nullptr;
    Gtk::Menu* popup = nullptr;
};

} // namespace Luwow::Gui
