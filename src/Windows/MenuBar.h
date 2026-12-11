#pragma once

#include <windows.h>
#include "ControlNodes/Menu.h"
#include "ControlNodes/MenuBar.h"

namespace Luwow::Gui {

// A menu whose popup was made, put in at the index among its menus
void insertMenu(MenuBar& bar, size_t index, Menu& added);

} // namespace Luwow::Gui
