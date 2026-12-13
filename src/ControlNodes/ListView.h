#pragma once

#include "Control.h"
#include "Property.h"

namespace Luwow::Gui {

// A scrolling list of items in a window, the user picking one. An item with items under it makes it a tree.
class ListView final : public Control, public NativeListView {
public:
    static constexpr const char* TypeName = "ListView";
    static const std::vector<Property<ListView>>& GetProperties();

    const char* typeName() const override { return TypeName; }
    void pushHandle(lua_State* L) override;
    const DefaultDescriptor* defaultDescriptor() const override { return &properties; }
    void readProperties(lua_State* L, int index) override;
    void sync(lua_State* L) override;

    ListViewDescriptor properties;

    // Its native control's, which the platform defines
    void createNative(Control* parent, size_t position) override;
    void destroyNative() override;
    void* getNativeHandle() const override;
    void setBounds(int left, int top, int width, int height) override;

    // The platform's. A path is the 0-based positions of an item at each level, empty for none.
    void setItems(const std::vector<ListItem>& items);
    void setSelected(const std::vector<int>& path);
    std::vector<int> getSelected() const;

    // For the platform: the user picked an item
    void selectionChanged() { syncFromNative(*this); }
};

} // namespace Luwow::Gui
