#pragma once

#include "Control.h"
#include "Property.h"

namespace Luwow::Gui {

// An item of a menu
class MenuItem final : public Control, public NativeMenuItem {
public:
    static constexpr const char* TypeName = "MenuItem";
    static const std::vector<Property<MenuItem>>& GetProperties();

    const char* typeName() const override { return TypeName; }
    void pushHandle(lua_State* L) override;
    std::vector<const char*> events() const override { return { "OnSelected" }; }
    void readProperties(lua_State* L, int index) override;

    MenuItemDescriptor properties;

    // Its native control's, which the platform defines
    void createNative(Control* parent, size_t position) override;
    void destroyNative() override;
    void* getNativeHandle() const override;

    // The platform's
    void setTitle(const std::string& title);

    // For the platform: the user picked it
    void selected() { fireFromNative(*this, "OnSelected"); }
};

} // namespace Luwow::Gui
