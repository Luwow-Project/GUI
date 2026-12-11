#include "ProgressBar.h"
#include "Window.h"

#include <glibmm/main.h>

namespace Luwow::Gui {

namespace {

// How often an indeterminate bar moves, in milliseconds
constexpr unsigned PulseStep = 100;

} // namespace

std::shared_ptr<ControlNode::ProgressBar> ControlNode::ProgressBar::create() {
    return std::make_shared<Gui::ProgressBar>();
}

void ProgressBar::createNative(Control* parent, size_t position) {
    (void)position;
    bar = Gtk::manage(new Gtk::ProgressBar());
    bar->set_fraction(properties.Value);
    if (properties.Width > 0 && properties.Height > 0) {
        bar->set_size_request(properties.Width, properties.Height);
    }
    areaOf(*parent)->put(*bar, properties.Left, properties.Top);
    bar->show();
    if (properties.Indeterminate) setIndeterminate(true);
}

void ProgressBar::destroyNative() {
    pulsing.disconnect();
    delete bar;
}

void ProgressBar::setValue(double value) {
    if (!pulsing.connected()) bar->set_fraction(value);
}

void ProgressBar::setIndeterminate(bool indeterminate) {
    if (indeterminate == pulsing.connected()) return;
    if (indeterminate) {
        pulsing = Glib::signal_timeout().connect([this] {
            bar->pulse();
            return true;
        }, PulseStep);
    } else {
        pulsing.disconnect();
        bar->set_fraction(properties.Value);
    }
}

void ProgressBar::setBounds(int left, int top, int width, int height) {
    moveWidget(*bar, left, top);
    if (width > 0 && height > 0) {
        bar->set_size_request(width, height);
    }
}

} // namespace Luwow::Gui
