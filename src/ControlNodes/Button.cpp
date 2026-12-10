#include "Button.h"
#include "Handle.h"
#include "Window.h"

namespace Luwow::Gui::ControlNode {

const std::vector<Property<Button>>& Button::GetProperties() {
    static const std::vector<Property<Button>> properties = withDefaultTextProperties<Button>({
        stringProperty<Button, &ButtonDescriptor::Caption>("Caption", [](Button& button) {
            button.native->setCaption(button.properties.Caption);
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

void Button::createNative(lua_State* L, Control* parent, size_t position) {
    (void)L;
    (void)position;
    native.reset(module->createButton(properties, nativeControl(*parent)));
    native->onCommand = eventHandler(*this, "OnPressed");
}

} // namespace Luwow::Gui::ControlNode
