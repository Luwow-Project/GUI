#include "Menu.h"
#include "Handle.h"
#include "MenuItem.h"

namespace Luwow::Gui::ControlNode {

const std::vector<Property<Menu>>& Menu::GetProperties() {
    static const std::vector<Property<Menu>> properties = {
        stringProperty<Menu, &MenuDescriptor::Title>("Title", [](Menu& menu) {
            menu.setTitle(menu.properties.Title);
        }),
    };
    return properties;
}

void Menu::pushHandle(lua_State* L) {
    Handle<Menu>::Push(L, shared_from_this());
}

bool Menu::acceptsChild(const Control& child) const {
    return dynamic_cast<const MenuItem*>(&child) != nullptr;
}

void Menu::readProperties(lua_State* L, int index) {
    readDescriptor<Menu>(L, index, properties);
}

} // namespace Luwow::Gui::ControlNode
