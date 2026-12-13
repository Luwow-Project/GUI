#pragma once

#include "ControlNodes/Window.h"

#include <gtkmm/box.h>
#include <gtkmm/layout.h>
#include <gtkmm/window.h>

namespace Luwow::Gui {

// The layout a control's widget is put in: its parent's, a window's area or the layout a container's native handle is
Gtk::Layout* areaOf(Control& parent);
// Moves the widget in the layout it's in
void moveWidget(Gtk::Widget& widget, int left, int top);

// The main loop's count of shown windows. Closing the last one ends the loop, and a window that's never
// shown doesn't keep it running.
void windowShown();
void windowClosed();

} // namespace Luwow::Gui
