#include "Button.h"
#include "Handle.h"

namespace Luwow::Gui::ControlNode {

const std::vector<Property<Button>>& Button::GetProperties() {
    static const std::vector<Property<Button>> properties = withDefaultTextProperties<Button>({
        stringProperty<Button, &ButtonDescriptor::Caption>("Caption", [](Button& button) {
            button.setCaption(button.properties.Caption);
        }),
    });
    return properties;
}

void Button::pushHandle(lua_State* L) {
    Handle<Button>::Push(L, shared_from_this());
}

void Button::readProperties(lua_State* L, int index) {
    readDescriptor<Button>(L, index, properties);
}

} // namespace Luwow::Gui::ControlNode
