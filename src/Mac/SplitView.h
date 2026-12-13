#pragma once

#include "ControlNodes/SplitView.h"

namespace Luwow::Gui {

// A panel's view, added at the index among its panes
void insertPane(SplitView& splitView, size_t index, void* pane);
// A pane's view is already out of it
void removePane(SplitView& splitView);

} // namespace Luwow::Gui
