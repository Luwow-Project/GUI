#include "Dropdown.h"
#include "Window.h"

namespace Luwow::Gui {

std::shared_ptr<ControlNode::Dropdown> ControlNode::Dropdown::create() {
    return std::make_shared<Gui::Dropdown>();
}

void Dropdown::createNative(Control* parent, size_t position) {
    (void)position;
    combo = Gtk::manage(new Gtk::ComboBoxText());
    setItems(properties.Items);
    setSelected(properties.SelectedIndex - 1);
    if (properties.Width > 0 && properties.Height > 0) {
        combo->set_size_request(properties.Width, properties.Height);
    }
    areaOf(*parent)->put(*combo, properties.Left, properties.Top);
    combo->show();

    changed = combo->signal_changed().connect([this] {
        if (!updating) selectionChanged();
    });
}

void Dropdown::destroyNative() {
    changed.disconnect();
    delete combo;
}

void Dropdown::setItems(const std::vector<std::string>& items) {
    updating = true;
    combo->remove_all();
    for (const std::string& item : items) combo->append(item);
    updating = false;
}

void Dropdown::setSelected(int index) {
    updating = true;
    combo->set_active(index);
    updating = false;
}

int Dropdown::getSelected() const {
    return combo->get_active_row_number();
}

void Dropdown::setBounds(int left, int top, int width, int height) {
    moveWidget(*combo, left, top);
    if (width > 0 && height > 0) {
        combo->set_size_request(width, height);
    }
}

} // namespace Luwow::Gui
