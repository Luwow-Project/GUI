#include "MenuBar.h"
#include "Handle.h"
#include "Menu.h"

namespace Luwow::Gui::ControlNode {

const std::vector<Property<MenuBar>>& MenuBar::GetProperties() {
    static const std::vector<Property<MenuBar>> properties;
    return properties;
}

void MenuBar::pushHandle(lua_State* L) {
    Handle<MenuBar>::Push(L, shared_from_this());
}

bool MenuBar::acceptsChild(const Control& child) const {
    return dynamic_cast<const Menu*>(&child) != nullptr;
}

void MenuBar::readProperties(lua_State* L, int index) {
    readDescriptor<MenuBar>(L, index, properties);
}

} // namespace Luwow::Gui::ControlNode
