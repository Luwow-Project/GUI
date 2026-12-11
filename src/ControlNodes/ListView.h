#pragma once

#include "Control.h"
#include "Property.h"

namespace Luwow::Gui::ControlNode {

// A scrolling list of items in a window, the user picking one. An item with items under it makes it a tree.
class ListView : public Control {
public:
    static constexpr const char* TypeName = "ListView";
    static const std::vector<Property<ListView>>& GetProperties();
    // Made by the platform, as its kind of ListView
    static std::shared_ptr<ListView> create();

    const char* typeName() const override { return TypeName; }
    void pushHandle(lua_State* L) override;
    const DefaultDescriptor* defaultDescriptor() const override { return &properties; }
    void readProperties(lua_State* L, int index) override;
    void sync(lua_State* L) override;

    ListViewDescriptor properties;

protected:
    // The platform's. A path is the 0-based positions of an item at each level, empty for none.
    virtual void setItems(const std::vector<ListItem>& items) = 0;
    virtual void setSelected(const std::vector<int>& path) = 0;
    virtual std::vector<int> getSelected() const = 0;

    // For the platform: the user picked an item
    void selectionChanged() { syncFromNative(*this); }
};

} // namespace Luwow::Gui::ControlNode
