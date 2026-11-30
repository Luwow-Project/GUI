#pragma once

#include "IGuiModule.h"

#include <gtkmm/progressbar.h>
#include <sigc++/connection.h>

namespace Luwow::Gui {

class Window;

// GTK's progress bar, pulsed by a timer while it's indeterminate
class ProgressBar : public IProgressBar {
public:
    ProgressBar(const ProgressBarDescriptor& descriptor, IControl* parent);
    ~ProgressBar() override;
    void* getNativeHandle() const override { return bar->gobj(); }

    void setValue(double value) override;
    void setIndeterminate(bool indeterminate) override;
    void setBounds(int left, int top, int width, int height) override;

private:
    Window* window = nullptr;
    Gtk::ProgressBar* bar = nullptr;
    sigc::connection pulsing;
    double value = 0;
};

} // namespace Luwow::Gui
