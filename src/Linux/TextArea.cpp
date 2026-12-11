#include "ControlNodes/TextArea.h"
#include "Window.h"

#include <gtkmm/scrolledwindow.h>
#include <gtkmm/textview.h>

namespace Luwow::Gui {

void TextArea::createNative(Control* parent, size_t position) {
    (void)position;
    textView = Gtk::manage(new Gtk::TextView());
    textView->get_buffer()->set_text(properties.Text);
    textView->set_wrap_mode(Gtk::WRAP_WORD_CHAR);

    scrolled = Gtk::manage(new Gtk::ScrolledWindow());
    scrolled->set_policy(Gtk::POLICY_AUTOMATIC, Gtk::POLICY_AUTOMATIC);
    scrolled->add(*textView);
    if (properties.Width > 0 && properties.Height > 0) {
        scrolled->set_size_request(properties.Width, properties.Height);
    }
    areaOf(*parent)->put(*scrolled, properties.Left, properties.Top);
    scrolled->show_all();

    changed = textView->get_buffer()->signal_changed().connect([this] {
        if (!updating) textChanged();
    });
}

void TextArea::destroyNative() {
    changed.disconnect();
    delete scrolled;
}

void* TextArea::getNativeHandle() const {
    return textView->gobj();
}

void TextArea::setText(const std::string& text) {
    updating = true;
    textView->get_buffer()->set_text(text);
    updating = false;
}

std::string TextArea::getText() const {
    return textView->get_buffer()->get_text();
}

void TextArea::setBounds(int left, int top, int width, int height) {
    moveWidget(*scrolled, left, top);
    if (width > 0 && height > 0) {
        scrolled->set_size_request(width, height);
    }
}

} // namespace Luwow::Gui
