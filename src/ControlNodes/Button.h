#pragma once

#include "Control.h"
#include "Property.h"

namespace Luwow::Gui::ControlNode {

// A push button in a window
class Button : public Control {
public:
    static constexpr const char* TypeName = "Button";
    static const std::vector<Property<Button>>& GetProperties();
    // Made by the platform, as its kind of Button
    static std::shared_ptr<Button> create();

    const char* typeName() const override { return TypeName; }
    void pushHandle(lua_State* L) override;
    std::vector<const char*> events() const override { return { "OnPressed" }; }
    const DefaultDescriptor* defaultDescriptor() const override { return &properties; }
    void readProperties(lua_State* L, int index) override;

    ButtonDescriptor properties;

protected:
    // The platform's
    virtual void setCaption(const std::string& caption) = 0;

    // For the platform: the user pressed it
    void pressed() { fireFromNative(*this, "OnPressed"); }
};

} // namespace Luwow::Gui::ControlNode
