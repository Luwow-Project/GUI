#pragma once

#include "ControlNodes/MenuBar.h"
#include <windows.h>

namespace Luwow::Gui {

class Window;
class Menu;

class MenuBar final : public ControlNode::MenuBar {
public:
    void createNative(Control* parent, size_t position) override;
    void destroyNative() override;
    void* getNativeHandle() const override { return menu; }

    // A menu whose popup was made, put in at the index among its menus
    void insertMenu(size_t index, Menu& added);

private:
    Window* window = nullptr;
    HMENU menu = nullptr;
};

} // namespace Luwow::Gui
