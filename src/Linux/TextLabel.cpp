#include "TextLabel.h"
#include "Window.h"

namespace Luwow::Gui {

std::shared_ptr<ControlNode::TextLabel> ControlNode::TextLabel::create() {
    return std::make_shared<Gui::TextLabel>();
}

void TextLabel::createNative(Control* parent, size_t position) {
    (void)position;
    label = Gtk::manage(new Gtk::Label(properties.Text));
    label->set_xalign(0.0f);
    label->set_yalign(0.0f);
    if (properties.Width > 0 && properties.Height > 0) {
        label->set_size_request(properties.Width, properties.Height);
    }
    areaOf(*parent)->put(*label, properties.Left, properties.Top);
    label->show();
}

void TextLabel::destroyNative() {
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
