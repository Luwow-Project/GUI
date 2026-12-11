#pragma once

#include "ControlNodes/Menu.h"

namespace Luwow::Gui {

class MenuItem;

// A menu of the menu bar: a submenu of items, shown through its item in the bar
class Menu final : public ControlNode::Menu {
public:
    void createNative(Control* parent, size_t position) override;
    void destroyNative() override;
    void* getNativeHandle() const override { return nativeSubmenu; }

    // The NSMenuItem the bar shows the menu with
    void* getNativeTopItem() const { return nativeTopItem; }
    // An item whose NSMenuItem was made, put in at the index among its items
    void insertItem(size_t index, MenuItem& item);

private:
    void setTitle(const std::string& title) override;

    void* nativeSubmenu = nullptr;
    void* nativeTopItem = nullptr;
};

} // namespace Luwow::Gui
