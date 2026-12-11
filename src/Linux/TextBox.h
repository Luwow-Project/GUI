#pragma once

#include "ControlNodes/TextBox.h"

#include <gtkmm/entry.h>
#include <sigc++/connection.h>

namespace Luwow::Gui {

class TextBox final : public ControlNode::TextBox {
public:
    void createNative(Control* parent, size_t position) override;
    void destroyNative() override;
    void* getNativeHandle() const override { return entry->gobj(); }
    void setBounds(int left, int top, int width, int height) override;

private:
    void setText(const std::string& text) override;
    std::string getText() const override;

    Gtk::Entry* entry = nullptr;
    sigc::connection changed;
    sigc::connection activated;
    sigc::connection focusLeft;
    bool updating = false;
};

} // namespace Luwow::Gui
