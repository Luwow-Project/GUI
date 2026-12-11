#include "Checkbox.h"
#include "Mnemonic.h"
#include "Window.h"

namespace Luwow::Gui {

std::shared_ptr<ControlNode::Checkbox> ControlNode::Checkbox::create() {
    return std::make_shared<Gui::Checkbox>();
}

void Checkbox::createNative(Control* parent, size_t position) {
    (void)position;
    check = Gtk::manage(new Gtk::CheckButton(windowsMnemonicToGtk(properties.Caption), true));
    check->set_active(properties.Checked);
    if (properties.Width > 0 && properties.Height > 0) {
        check->set_size_request(properties.Width, properties.Height);
    }
    areaOf(*parent)->put(*check, properties.Left, properties.Top);
    check->show();

    toggledConnection = check->signal_toggled().connect([this] {
        if (!updating) toggled();
    });
}

void Checkbox::destroyNative() {
    toggledConnection.disconnect();
    delete check;
}

void Checkbox::setCaption(const std::string& caption) {
    check->set_label(windowsMnemonicToGtk(caption));
}

void Checkbox::setChecked(bool checked) {
    updating = true;
    check->set_active(checked);
    updating = false;
}

bool Checkbox::isChecked() const {
    return check->get_active();
}

void Checkbox::setBounds(int left, int top, int width, int height) {
    moveWidget(*check, left, top);
    if (width > 0 && height > 0) {
        check->set_size_request(width, height);
    }
}

} // namespace Luwow::Gui
