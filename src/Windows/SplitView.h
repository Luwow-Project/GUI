#pragma once

#include <windows.h>
#include "ControlNodes/SplitView.h"

namespace Luwow::Gui {

// A panel's native window, made with the split view as its parent, put in at the index among its panes
void insertPane(SplitView& split, size_t index, HWND pane);
// A pane whose native window is gone, which is only compared
void removePane(SplitView& split, HWND pane);

} // namespace Luwow::Gui
