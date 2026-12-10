#include "TextBox.h"
#include "Handle.h"
#include "Window.h"

namespace Luwow::Gui::ControlNode {

const std::vector<Property<TextBox>>& TextBox::GetProperties() {
    static const std::vector<Property<TextBox>> properties = withDefaultTextProperties<TextBox>({
        stringProperty<TextBox, &TextBoxDescriptor::Text>("Text", [](TextBox& textBox) {
            textBox.native->setText(textBox.properties.Text);
        }, false),
    });
    return properties;
}

void TextBox::pushHandle(lua_State* L) {
    Handle<TextBox>::Push(L, shared_from_this());
}

void TextBox::readProperties(lua_State* L, int index) {
    readDescriptor<TextBox>(L, index, properties);
}

void TextBox::createNative(lua_State* L, Control* parent, size_t position) {
    (void)L;
    (void)position;
    native.reset(module->createTextBox(properties, nativeControl(*parent)));
    native->onTextChanged = syncHandler(*this);
    std::weak_ptr<Control> weak = shared_from_this();
    native->onCommitted = [weak](bool enter) {
        fireFromNative(weak, "OnCommitted", [enter](lua_State* L) {
            lua_pushboolean(L, enter);
            return 1;
        });
    };
}

void TextBox::sync(lua_State* L) {
    TextBoxDescriptor before = properties;
    properties.Text = native->getText();
    fireChanges(L, *this, before);
}

} // namespace Luwow::Gui::ControlNode
