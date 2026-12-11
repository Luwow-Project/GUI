#pragma once

#include "ControlNodes/SplitView.h"

#include <gtkmm/paned.h>

namespace Luwow::Gui {

// A panel's area, put in at the index among its panes
void insertPane(SplitView& split, size_t index, Gtk::Widget& pane);
// A pane whose widget is gone, which is only compared
void removePane(SplitView& split, Gtk::Widget* pane);

} // namespace Luwow::Gui
