#pragma once

#include "Control.h"
#include "Property.h"

namespace Luwow::Gui::ControlNode {

// A menu of a menu bar, with menu items as its children
class Menu : public Control {
public:
    static constexpr const char* TypeName = "Menu";
    static const std::vector<Property<Menu>>& GetProperties();
    // Made by the platform, as its kind of Menu
    static std::shared_ptr<Menu> create();

    const char* typeName() const override { return TypeName; }
    void pushHandle(lua_State* L) override;
    bool takesChildren() const override { return true; }
    bool acceptsChild(const Control& child) const override;
    void readProperties(lua_State* L, int index) override;

    MenuDescriptor properties;

protected:
    // The platform's
    virtual void setTitle(const std::string& title) = 0;
};

} // namespace Luwow::Gui::ControlNode
