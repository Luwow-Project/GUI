#include "MenuItem.h"
#include "Handle.h"

namespace Luwow::Gui::ControlNode {

const std::vector<Property<MenuItem>>& MenuItem::GetProperties() {
    static const std::vector<Property<MenuItem>> properties = {
        stringProperty<MenuItem, &MenuItemDescriptor::Title>("Title", [](MenuItem& item) {
            item.setTitle(item.properties.Title);
        }),
    };
    return properties;
}

void MenuItem::pushHandle(lua_State* L) {
    Handle<MenuItem>::Push(L, shared_from_this());
}

void MenuItem::readProperties(lua_State* L, int index) {
    readDescriptor<MenuItem>(L, index, properties);
}

} // namespace Luwow::Gui::ControlNode
