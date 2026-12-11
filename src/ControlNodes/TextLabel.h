#pragma once

#include "Control.h"
#include "Property.h"

namespace Luwow::Gui::ControlNode {

// A static text label in a window
class TextLabel : public Control {
public:
    static constexpr const char* TypeName = "TextLabel";
    static const std::vector<Property<TextLabel>>& GetProperties();
    // Made by the platform, as its kind of TextLabel
    static std::shared_ptr<TextLabel> create();

    const char* typeName() const override { return TypeName; }
    void pushHandle(lua_State* L) override;
    const DefaultDescriptor* defaultDescriptor() const override { return &properties; }
    void readProperties(lua_State* L, int index) override;

    TextLabelDescriptor properties;

protected:
    // The platform's
    virtual void setText(const std::string& text) = 0;
};

} // namespace Luwow::Gui::ControlNode
