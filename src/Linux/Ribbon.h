#pragma once

#include "ControlNodes/Ribbon.h"

#include <gtkmm/layout.h>
#include <gtkmm/notebook.h>

namespace Luwow::Gui {

// A tab whose page was made, put in at the 0-based index among its tabs
void insertTab(Ribbon& ribbon, size_t index, RibbonTab& tab);
// A tab whose page is gone, which is only compared
void removeTab(Ribbon& ribbon, RibbonTab& tab);

} // namespace Luwow::Gui
