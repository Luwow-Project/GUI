#pragma once

#include <windows.h>
#include "ControlNodes/Menu.h"
#include "ControlNodes/MenuItem.h"

namespace Luwow::Gui {

// An item made in the menu's window, put in at the index among its items
void insertItem(Menu& menu, size_t index, MenuItem& item);

} // namespace Luwow::Gui
