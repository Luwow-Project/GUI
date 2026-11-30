#include "ProgressBar.h"
#include "Window.h"

#include <glibmm/main.h>

namespace Luwow::Gui {

namespace {

// How often an indeterminate bar moves, in milliseconds
constexpr unsigned PulseStep = 100;

} // namespace

ProgressBar::ProgressBar(const ProgressBarDescriptor& descriptor, IControl* parent) : value(descriptor.Value) {
    window = windowOf(parent);

    bar = Gtk::manage(new Gtk::ProgressBar());
    bar->set_fraction(value);
    if (descriptor.Width > 0 && descriptor.Height > 0) {
        bar->set_size_request(descriptor.Width, descriptor.Height);
    }
    areaOf(parent)->put(*bar, descriptor.Left, descriptor.Top);
    bar->show();
    if (descriptor.Indeterminate) setIndeterminate(true);
}

ProgressBar::~ProgressBar() {
    pulsing.disconnect();
    delete bar;
}

void ProgressBar::setValue(double value) {
    this->value = value;
    if (!pulsing.connected()) bar->set_fraction(value);
}

// Shows the value again once it stops
void ProgressBar::setIndeterminate(bool indeterminate) {
    if (indeterminate == pulsing.connected()) return;
    if (indeterminate) {
        pulsing = Glib::signal_timeout().connect([this] {
            bar->pulse();
            return true;
        }, PulseStep);
    } else {
        pulsing.disconnect();
        bar->set_fraction(value);
    }
}

void ProgressBar::setBounds(int left, int top, int width, int height) {
    moveWidget(*bar, left, top);
    if (width > 0 && height > 0) {
        bar->set_size_request(width, height);
    }
}

} // namespace Luwow::Gui
