#pragma once

#include "ControlNodes/TextArea.h"

#include <gtkmm/scrolledwindow.h>
#include <gtkmm/textview.h>
#include <sigc++/connection.h>

namespace Luwow::Gui {

class TextArea final : public ControlNode::TextArea {
public:
    void createNative(Control* parent, size_t position) override;
    void destroyNative() override;
    void* getNativeHandle() const override { return textView->gobj(); }
    void setBounds(int left, int top, int width, int height) override;

private:
    void setText(const std::string& text) override;
    std::string getText() const override;

    Gtk::ScrolledWindow* scrolled = nullptr;
    Gtk::TextView* textView = nullptr;
    sigc::connection changed;
    bool updating = false;
};

} // namespace Luwow::Gui
