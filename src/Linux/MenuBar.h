#pragma once

#include "ControlNodes/Menu.h"
#include "ControlNodes/MenuBar.h"

#include <gtkmm/menubar.h>
#include <gtkmm/menuitem.h>

namespace Luwow::Gui {

// A menu whose title was made, put in at the index among its menus
void insertMenu(MenuBar& bar, size_t index, Menu& menu);

} // namespace Luwow::Gui
