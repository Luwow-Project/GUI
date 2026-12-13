#pragma once

#include "Control.h"
#include "Property.h"

namespace Luwow::Gui {

// A list of items in a window, the user picking one
class Dropdown final : public Control, public NativeDropdown {
public:
    static constexpr const char* TypeName = "Dropdown";
    static const std::vector<Property<Dropdown>>& GetProperties();

    const char* typeName() const override { return TypeName; }
    void pushHandle(lua_State* L) override;
    const DefaultDescriptor* defaultDescriptor() const override { return &properties; }
    void readProperties(lua_State* L, int index) override;
    void sync(lua_State* L) override;

    DropdownDescriptor properties;

    // Its native control's, which the platform defines
    void createNative(Control* parent, size_t position) override;
    void destroyNative() override;
    void* getNativeHandle() const override;
    void setBounds(int left, int top, int width, int height) override;

    // The platform's. The index is 0-based, -1 for no item.
    void setItems(const std::vector<std::string>& items);
    void setSelected(int index);
    int getSelected() const;

    // For the platform: the user picked an item
    void selectionChanged() { syncFromNative(*this); }
};

} // namespace Luwow::Gui
