#include "TextBox.h"
#include "Handle.h"

namespace Luwow::Gui::ControlNode {

const std::vector<Property<TextBox>>& TextBox::GetProperties() {
    static const std::vector<Property<TextBox>> properties = withDefaultTextProperties<TextBox>({
        stringProperty<TextBox, &TextBoxDescriptor::Text>("Text", [](TextBox& textBox) {
            textBox.setText(textBox.properties.Text);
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

void TextBox::committed(bool enter) {
    fireFromNative(*this, "OnCommitted", [enter](lua_State* L) {
        lua_pushboolean(L, enter);
        return 1;
    });
}

void TextBox::sync(lua_State* L) {
    TextBoxDescriptor before = properties;
    properties.Text = getText();
    fireChanges(L, *this, before);
}

} // namespace Luwow::Gui::ControlNode
