#include "TextArea.h"
#include "Handle.h"
#include "Window.h"

namespace Luwow::Gui::ControlNode {

const std::vector<Property<TextArea>>& TextArea::GetProperties() {
    static const std::vector<Property<TextArea>> properties = withDefaultTextProperties<TextArea>({
        stringProperty<TextArea, &TextAreaDescriptor::Text>("Text", [](TextArea& textArea) {
            textArea.native->setText(textArea.properties.Text);
        }, false),
    });
    return properties;
}

void TextArea::pushHandle(lua_State* L) {
    Handle<TextArea>::Push(L, shared_from_this());
}

void TextArea::readProperties(lua_State* L, int index) {
    readDescriptor<TextArea>(L, index, properties);
}

void TextArea::createNative(lua_State* L, Control* parent, size_t position) {
    (void)L;
    (void)position;
    native.reset(module->createTextArea(properties, nativeControl(*parent)));
    native->onTextChanged = syncHandler(*this);
}

void TextArea::sync(lua_State* L) {
    TextAreaDescriptor before = properties;
    properties.Text = native->getText();
    fireChanges(L, *this, before);
}

} // namespace Luwow::Gui::ControlNode
