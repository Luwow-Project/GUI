#pragma once

#include "ControlNodes/Window.h"

namespace Luwow::Gui {

// The view a control's view is a subview of: its parent's, a window's content view or the view a container's native
// handle is
void* contentViewOf(Control& parent);
// Keeps a button, text field, pop-up button or progress indicator at least the size its content needs, as GTK keeps a
// widget at its minimum size
void fitView(void* view);
// The main menu the window's MenuBar shows while it's key, nullptr for the default one
void setMenu(Window& window, void* menu);
// Shows the key window's menu in the menu bar, or else the frontmost open window's that has a MenuBar, or else the
// default one
void showKeyWindowMenu();

// The main loop's count of shown windows. Closing the last one ends the loop, and a window that's never
// shown doesn't keep it running.
void windowShown();
void windowClosed();

} // namespace Luwow::Gui
