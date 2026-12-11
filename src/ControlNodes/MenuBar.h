#pragma once

#include "Control.h"
#include "Property.h"

namespace Luwow::Gui::ControlNode {

// A window's menu bar, with menus as its children. A window has one at most.
class MenuBar : public Control {
public:
    static constexpr const char* TypeName = "MenuBar";
    static const std::vector<Property<MenuBar>>& GetProperties();
    // Made by the platform, as its kind of MenuBar
    static std::shared_ptr<MenuBar> create();

    const char* typeName() const override { return TypeName; }
    void pushHandle(lua_State* L) override;
    bool takesChildren() const override { return true; }
    bool acceptsChild(const Control& child) const override;
    void readProperties(lua_State* L, int index) override;

    MenuBarDescriptor properties;
};

} // namespace Luwow::Gui::ControlNode
