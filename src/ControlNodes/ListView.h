#pragma once

#include "Control.h"
#include "Property.h"

namespace Luwow::Gui::ControlNode {

// A scrolling list of items in a window, the user picking one. An item with items under it makes it a tree.
class ListView : public Control {
public:
    static constexpr const char* TypeName = "ListView";
    static const std::vector<Property<ListView>>& GetProperties();

    using Control::Control;
    const char* typeName() const override { return TypeName; }
    void pushHandle(lua_State* L) override;
    const DefaultDescriptor* defaultDescriptor() const override { return &properties; }
    void readProperties(lua_State* L, int index) override;
    void createNative(lua_State* L, Control* parent, size_t position) override;
    void destroyNative() override { native.reset(); }
    void sync(lua_State* L) override;

    ListViewDescriptor properties;
    std::unique_ptr<IListView> native;
};

} // namespace Luwow::Gui::ControlNode
