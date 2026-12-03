#include "TextLabel.h"
#include "Window.h"

#include <stdexcept>

namespace Luwow::Gui {

TextLabel::TextLabel(const TextLabelDescriptor& descriptor, IControl* parent) {
    window = windowOf(parent);

    label = Gtk::manage(new Gtk::Label(descriptor.Text));
    label->set_xalign(0.0f);
    label->set_yalign(0.0f);
    if (descriptor.Width > 0 && descriptor.Height > 0) {
        label->set_size_request(descriptor.Width, descriptor.Height);
    }
    areaOf(parent)->put(*label, descriptor.Left, descriptor.Top);
    label->show();
}

TextLabel::~TextLabel() {
    delete label;
}

void TextLabel::setText(const std::string& text) {
    label->set_text(text);
}

void TextLabel::setBounds(int left, int top, int width, int height) {
    moveWidget(*label, left, top);
    if (width > 0 && height > 0) {
        label->set_size_request(width, height);
    }
}

} // namespace Luwow::Gui
