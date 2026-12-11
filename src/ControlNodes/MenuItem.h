#pragma once

#include "Control.h"
#include "Property.h"

namespace Luwow::Gui::ControlNode {

// An item of a menu
class MenuItem : public Control {
public:
    static constexpr const char* TypeName = "MenuItem";
    static const std::vector<Property<MenuItem>>& GetProperties();
    // Made by the platform, as its kind of MenuItem
    static std::shared_ptr<MenuItem> create();

    const char* typeName() const override { return TypeName; }
    void pushHandle(lua_State* L) override;
    std::vector<const char*> events() const override { return { "OnSelected" }; }
    void readProperties(lua_State* L, int index) override;

    MenuItemDescriptor properties;

protected:
    // The platform's
    virtual void setTitle(const std::string& title) = 0;

    // For the platform: the user picked it
    void selected() { fireFromNative(*this, "OnSelected"); }
};

} // namespace Luwow::Gui::ControlNode
