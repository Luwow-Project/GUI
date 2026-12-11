#pragma once

#include "Control.h"
#include "Property.h"

namespace Luwow::Gui::ControlNode {

// A multi-line text field in a window
class TextArea : public Control {
public:
    static constexpr const char* TypeName = "TextArea";
    static const std::vector<Property<TextArea>>& GetProperties();
    // Made by the platform, as its kind of TextArea
    static std::shared_ptr<TextArea> create();

    const char* typeName() const override { return TypeName; }
    void pushHandle(lua_State* L) override;
    const DefaultDescriptor* defaultDescriptor() const override { return &properties; }
    void readProperties(lua_State* L, int index) override;
    void sync(lua_State* L) override;

    TextAreaDescriptor properties;

protected:
    // The platform's
    virtual void setText(const std::string& text) = 0;
    virtual std::string getText() const = 0;

    // For the platform: the user changed the text
    void textChanged() { syncFromNative(*this); }
};

} // namespace Luwow::Gui::ControlNode
