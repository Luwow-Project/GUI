#include "TextBox.h"
#include "Window.h"

#include <stdexcept>

namespace Luwow::Gui {

TextBox::TextBox(const TextBoxDescriptor& descriptor, IControl* parent) {
    window = windowOf(parent);

    entry = Gtk::manage(new Gtk::Entry());
    entry->set_width_chars(0);
    entry->set_text(descriptor.Text);
    if (descriptor.Width > 0 && descriptor.Height > 0) {
        entry->set_size_request(descriptor.Width, descriptor.Height);
    }
    areaOf(parent)->put(*entry, descriptor.Left, descriptor.Top);
    entry->show();

    changed = entry->signal_changed().connect([this] {
        if (!updating && onTextChanged) onTextChanged();
    });
    scrolled = entry->property_scroll_offset().signal_changed().connect([this] {
        if (onScrolled) onScrolled();
    });
    activated = entry->signal_activate().connect([this] { committed(true); });
    focusLeft = entry->signal_focus_out_event().connect([this](GdkEventFocus*) {
        committed(false);
        return false;
    });
}

TextBox::~TextBox() {
    changed.disconnect();
    scrolled.disconnect();
    activated.disconnect();
    focusLeft.disconnect();
    delete entry;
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
