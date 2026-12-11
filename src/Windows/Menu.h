#pragma once

#include "ControlNodes/Menu.h"
#include <windows.h>

namespace Luwow::Gui {

class Window;
class MenuItem;

// A menu of a menu bar, a popup of items
class Menu final : public ControlNode::Menu {
public:
    void createNative(Control* parent, size_t position) override;
    void destroyNative() override;
    void* getNativeHandle() const override { return popup; }

    HMENU getPopup() const { return popup; }
    // The bar it was put in, and the bar's window
    void attach(HMENU bar, Window* window);
    // An item made in the menu's window, put in at the index among its items
    void insertItem(size_t index, MenuItem& item);

private:
    void setTitle(const std::string& title) override;
    // The menu's position in its bar, -1 if it isn't there
    int positionInBar() const;

    HMENU popup = nullptr;
    HMENU bar = nullptr;
    Window* window = nullptr;
};

} // namespace Luwow::Gui
