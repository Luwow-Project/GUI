#pragma once

#include "ControlNodes/MenuBar.h"

#include <gtkmm/menubar.h>

namespace Luwow::Gui {

class Menu;

class MenuBar final : public ControlNode::MenuBar {
public:
    void createNative(Control* parent, size_t position) override;
    void destroyNative() override;
    void* getNativeHandle() const override { return menuBar->gobj(); }
    // A menu whose title was made, put in at the index among its menus
    void insertMenu(size_t index, Menu& menu);

private:
    Gtk::MenuBar* menuBar = nullptr;
};

} // namespace Luwow::Gui
