#pragma once

#include "ControlNodes/Ribbon.h"

namespace Luwow::Gui {

// A tab whose item was made, put in at the 0-based index among its tabs
void insertTab(Ribbon& ribbon, size_t index, RibbonTab& tab);
// A tab whose item is gone, which is only compared
void removeTab(Ribbon& ribbon, RibbonTab& tab);

} // namespace Luwow::Gui
