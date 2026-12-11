#pragma once

#include "Control.h"
#include "Property.h"

namespace Luwow::Gui {

// A menu of a menu bar, with menu items as its children
class Menu final : public Control, public NativeMenu {
public:
    static constexpr const char* TypeName = "Menu";
    static const std::vector<Property<Menu>>& GetProperties();

    const char* typeName() const override { return TypeName; }
    void pushHandle(lua_State* L) override;
    bool takesChildren() const override { return true; }
    bool acceptsChild(const Control& child) const override;
    void readProperties(lua_State* L, int index) override;

    MenuDescriptor properties;

    // Its native control's, which the platform defines
    void createNative(Control* parent, size_t position) override;
    void destroyNative() override;
    void* getNativeHandle() const override;

    // The platform's
    void setTitle(const std::string& title);
};

} // namespace Luwow::Gui
