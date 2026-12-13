#pragma once

#include <windows.h>
#include "ControlNodes/Window.h"

namespace Luwow::Gui {

// The native window a control is made in: its parent's
HWND hostOf(Control& parent);
// The window was destroyed, by close() or the user, along with its child controls and menu bar
void destroyed(Window& window);

// The system's message font with text the size in pixels high, made once for each size and kept. NULL for 0, the
// system font controls have by default.
HFONT messageFont(int size);
// Draws what's behind a part of a control again, from its client area's top left, for a control that draws no
// background to draw over
void redrawBehind(HWND control, RECT area);
// Disables a TextLabel, without having to make the control static.
extern const wchar_t* const DisabledLabelProperty;
// Marks a control's system font size property.
extern const wchar_t* const TextSizeProperty;
// Removes the properties above, and destroys the control
void destroyControl(HWND control);

// The main loop's count of shown windows. Closing the last one ends the loop, and a window that's never
// shown doesn't keep it running.
void windowShown();
void windowClosed();

} // namespace Luwow::Gui
