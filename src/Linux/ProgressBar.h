#pragma once

#include "ControlNodes/ProgressBar.h"

#include <gtkmm/progressbar.h>
#include <sigc++/connection.h>

namespace Luwow::Gui {

// GTK's progress bar, pulsed by a timer while it's indeterminate
class ProgressBar final : public ControlNode::ProgressBar {
public:
    void createNative(Control* parent, size_t position) override;
    void destroyNative() override;
    void* getNativeHandle() const override { return bar->gobj(); }
    void setBounds(int left, int top, int width, int height) override;

private:
    void setValue(double value) override;
    // Shows its Value again once it stops
    void setIndeterminate(bool indeterminate) override;

    Gtk::ProgressBar* bar = nullptr;
    sigc::connection pulsing;
};

} // namespace Luwow::Gui
