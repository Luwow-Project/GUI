#pragma once

#include "ControlNodes/Menu.h"
#include "ControlNodes/MenuBar.h"

namespace Luwow::Gui {

// A menu whose items were made, put in at the index among its menus
void insertMenu(MenuBar& bar, size_t index, Menu& menu);

void* defaultMainMenu();

} // namespace Luwow::Gui
