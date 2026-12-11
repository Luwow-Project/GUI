#pragma once

#include "ControlNodes/MenuItem.h"

#include <gtkmm/menuitem.h>
#include <sigc++/connection.h>

namespace Luwow::Gui {

class MenuItem final : public ControlNode::MenuItem {
public:
    void createNative(Control* parent, size_t position) override;
    void destroyNative() override;
    void* getNativeHandle() const override { return item->gobj(); }

    Gtk::MenuItem* getWidget() const { return item; }

private:
    void setTitle(const std::string& title) override;

    Gtk::MenuItem* item = nullptr;
    sigc::connection activate;
};

} // namespace Luwow::Gui
