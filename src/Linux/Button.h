#pragma once

#include "ControlNodes/Button.h"

#include <gtkmm/button.h>
#include <sigc++/connection.h>

namespace Luwow::Gui {

class Button final : public ControlNode::Button {
public:
    void createNative(Control* parent, size_t position) override;
    void destroyNative() override;
    void* getNativeHandle() const override { return button->gobj(); }
    void setBounds(int left, int top, int width, int height) override;

private:
    void setCaption(const std::string& caption) override;

    Gtk::Button* button = nullptr;
    sigc::connection clicked;
};

} // namespace Luwow::Gui
