#include "ControlNodes/TextBox.h"
#include "Window.h"

#include <gtkmm/entry.h>

namespace Luwow::Gui {

void TextBox::createNative(Control* parent, size_t position) {
    (void)position;
    entry = Gtk::manage(new Gtk::Entry());
    entry->set_width_chars(0);
    entry->set_text(properties.Text);
    if (properties.Width > 0 && properties.Height > 0) {
        entry->set_size_request(properties.Width, properties.Height);
    }
    areaOf(*parent)->put(*entry, properties.Left, properties.Top);
    entry->show();

    changed = entry->signal_changed().connect([this] {
        if (!updating) textChanged();
    });
    activated = entry->signal_activate().connect([this] { committed(true); });
    focusLeft = entry->signal_focus_out_event().connect([this](GdkEventFocus*) {
        committed(false);
        return false;
    });
}

void TextBox::destroyNative() {
    changed.disconnect();
    activated.disconnect();
    focusLeft.disconnect();
    delete entry;
}

void* TextBox::getNativeHandle() const {
    return entry->gobj();
}

void TextBox::setText(const std::string& text) {
    updating = true;
    entry->set_text(text);
    updating = false;
}

std::string TextBox::getText() const {
    return entry->get_text();
}

void TextBox::setBounds(int left, int top, int width, int height) {
    moveWidget(*entry, left, top);
    if (width > 0 && height > 0) {
        entry->set_size_request(width, height);
    }
}

} // namespace Luwow::Gui
