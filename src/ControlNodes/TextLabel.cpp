#include "TextLabel.h"
#include "Handle.h"
#include "Window.h"

namespace Luwow::Gui::ControlNode {

const std::vector<Property<TextLabel>>& TextLabel::GetProperties() {
    static const std::vector<Property<TextLabel>> properties = withDefaultTextProperties<TextLabel>({
        stringProperty<TextLabel, &TextLabelDescriptor::Text>("Text", [](TextLabel& label) {
            label.native->setText(label.properties.Text);
        }),
    });
    return properties;
}

void TextLabel::pushHandle(lua_State* L) {
    Handle<TextLabel>::Push(L, shared_from_this());
}

void TextLabel::readProperties(lua_State* L, int index) {
    readDescriptor<TextLabel>(L, index, properties);
}

void TextLabel::createNative(lua_State* L, Control* parent, size_t position) {
    (void)L;
    (void)position;
    native.reset(module->createTextLabel(properties, nativeControl(*parent)));
}

} // namespace Luwow::Gui::ControlNode
