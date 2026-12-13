#include "ControlNodes/Button.h"
#include "Mnemonic.h"
#include "Window.h"

#include <gtkmm/button.h>

namespace Luwow::Gui {

void Button::createNative(Control* parent, size_t position) {
    (void)position;
    button = Gtk::manage(new Gtk::Button(windowsMnemonicToGtk(properties.Caption), true));
    if (properties.Width > 0 && properties.Height > 0) {
        button->set_size_request(properties.Width, properties.Height);
    }
    areaOf(*parent)->put(*button, properties.Left, properties.Top);
    button->show();

    clicked = button->signal_clicked().connect([this] { pressed(); });
}

// Taken out of its window, which stays until its children are gone
void Button::destroyNative() {
    clicked.disconnect();
    delete button;
}

void* Button::getNativeHandle() const {
    return button->gobj();
}

void Button::setCaption(const std::string& caption) {
    button->set_label(windowsMnemonicToGtk(caption));
}

void Button::setBounds(int left, int top, int width, int height) {
    moveWidget(*button, left, top);
    if (width > 0 && height > 0) {
        button->set_size_request(width, height);
    }
}

} // namespace Luwow::Gui
