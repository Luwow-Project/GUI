#pragma once

#include "Control.h"
#include "Property.h"

namespace Luwow::Gui::ControlNode {

// A single-line text field in a window
class TextBox : public Control {
public:
    static constexpr const char* TypeName = "TextBox";
    static const std::vector<Property<TextBox>>& GetProperties();
    // Made by the platform, as its kind of TextBox
    static std::shared_ptr<TextBox> create();

    const char* typeName() const override { return TypeName; }
    void pushHandle(lua_State* L) override;
    std::vector<const char*> events() const override { return { "OnCommitted" }; }
    const DefaultDescriptor* defaultDescriptor() const override { return &properties; }
    void readProperties(lua_State* L, int index) override;
    void sync(lua_State* L) override;

    TextBoxDescriptor properties;

protected:
    // The platform's
    virtual void setText(const std::string& text) = 0;
    virtual std::string getText() const = 0;

    // For the platform
    // The user changed the text
    void textChanged() { syncFromNative(*this); }
    // The user pressed Enter in it, or it lost the focus. What it runs may take the text box away.
    void committed(bool enter);
};

} // namespace Luwow::Gui::ControlNode
