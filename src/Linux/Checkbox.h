#pragma once

#include "ControlNodes/Checkbox.h"

#include <gtkmm/checkbutton.h>
#include <sigc++/connection.h>

namespace Luwow::Gui {

class Checkbox final : public ControlNode::Checkbox {
public:
    void createNative(Control* parent, size_t position) override;
    void destroyNative() override;
    void* getNativeHandle() const override { return check->gobj(); }
    void setBounds(int left, int top, int width, int height) override;

private:
    void setCaption(const std::string& caption) override;
    void setChecked(bool checked) override;
    bool isChecked() const override;

    Gtk::CheckButton* check = nullptr;
    sigc::connection toggledConnection;
    bool updating = false;
};

} // namespace Luwow::Gui
