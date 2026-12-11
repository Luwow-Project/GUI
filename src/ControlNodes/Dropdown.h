#pragma once

#include "Control.h"
#include "Property.h"

namespace Luwow::Gui::ControlNode {

// A list of items in a window, the user picking one
class Dropdown : public Control {
public:
    static constexpr const char* TypeName = "Dropdown";
    static const std::vector<Property<Dropdown>>& GetProperties();
    // Made by the platform, as its kind of Dropdown
    static std::shared_ptr<Dropdown> create();

    const char* typeName() const override { return TypeName; }
    void pushHandle(lua_State* L) override;
    const DefaultDescriptor* defaultDescriptor() const override { return &properties; }
    void readProperties(lua_State* L, int index) override;
    void sync(lua_State* L) override;

    DropdownDescriptor properties;

protected:
    // The platform's. The index is 0-based, -1 for no item.
    virtual void setItems(const std::vector<std::string>& items) = 0;
    virtual void setSelected(int index) = 0;
    virtual int getSelected() const = 0;

    // For the platform: the user picked an item
    void selectionChanged() { syncFromNative(*this); }
};

} // namespace Luwow::Gui::ControlNode
