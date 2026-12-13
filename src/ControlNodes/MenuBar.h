#pragma once

#include "Control.h"
#include "Property.h"

namespace Luwow::Gui {

// A window's menu bar, with menus as its children. A window has one at most.
class MenuBar final : public Control, public NativeMenuBar {
public:
    static constexpr const char* TypeName = "MenuBar";
    static const std::vector<Property<MenuBar>>& GetProperties();

    const char* typeName() const override { return TypeName; }
    void pushHandle(lua_State* L) override;
    bool takesChildren() const override { return true; }
    bool acceptsChild(const Control& child) const override;
    void readProperties(lua_State* L, int index) override;

    MenuBarDescriptor properties;

    // Its native control's, which the platform defines
    void createNative(Control* parent, size_t position) override;
    void destroyNative() override;
    void* getNativeHandle() const override;
};

} // namespace Luwow::Gui
