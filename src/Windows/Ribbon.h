#pragma once

#include <windows.h>
#include "ControlNodes/Ribbon.h"

namespace Luwow::Gui {

// A tab whose page was made with the ribbon as its parent, put in at the 0-based index among its tabs
void insertTab(Ribbon& ribbon, size_t index, RibbonTab& tab);
// A tab whose page is gone, which is only compared
void removeTab(Ribbon& ribbon, RibbonTab& tab);
// A tab's title changed
void retitle(Ribbon& ribbon, RibbonTab& tab);

} // namespace Luwow::Gui
