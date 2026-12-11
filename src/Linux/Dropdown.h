#pragma once

#include "ControlNodes/Dropdown.h"

#include <gtkmm/comboboxtext.h>
#include <sigc++/connection.h>

namespace Luwow::Gui {

class Dropdown final : public ControlNode::Dropdown {
public:
    void createNative(Control* parent, size_t position) override;
    void destroyNative() override;
    void* getNativeHandle() const override { return combo->gobj(); }
    void setBounds(int left, int top, int width, int height) override;

private:
    void setItems(const std::vector<std::string>& items) override;
    void setSelected(int index) override;
    int getSelected() const override;

    Gtk::ComboBoxText* combo = nullptr;
    sigc::connection changed;
    bool updating = false;
};

} // namespace Luwow::Gui
