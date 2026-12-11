#pragma once

#include "ControlNodes/MenuBar.h"

namespace Luwow::Gui {

class Window;
class Menu;

class MenuBar final : public ControlNode::MenuBar {
public:
    void createNative(Control* parent, size_t position) override;
    void destroyNative() override;
    void* getNativeHandle() const override { return nativeMainMenu; }
    // A menu whose items were made, put in at the index among its menus
    void insertMenu(size_t index, Menu& menu);

private:
    Window* window = nullptr;
    void* nativeMainMenu = nullptr;
};

void* defaultMainMenu();

} // namespace Luwow::Gui
