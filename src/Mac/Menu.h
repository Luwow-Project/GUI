#pragma once

#include "ControlNodes/Menu.h"
#include "ControlNodes/MenuItem.h"

namespace Luwow::Gui {

// An item whose NSMenuItem was made, put in at the index among its items
void insertItem(Menu& menu, size_t index, MenuItem& item);

} // namespace Luwow::Gui
