#pragma once

#include "Control.h"
#include "Property.h"

namespace Luwow::Gui::ControlNode {

// Two Panels side by side, or one above the other when its Orientation is Vertical, with a divider between them that
// the user drags, resizing both.
class SplitView : public Control {
public:
    static constexpr const char* TypeName = "SplitView";
    static const std::vector<Property<SplitView>>& GetProperties();

    using Control::Control;
    const char* typeName() const override { return TypeName; }
    void pushHandle(lua_State* L) override;
    bool takesChildren() const override { return true; }
    bool acceptsChild(const Control& child) const override;
    std::string refuseChild(const Control& child) const override;
    const DefaultDescriptor* defaultDescriptor() const override { return &properties; }
    void readProperties(lua_State* L, int index) override;
    void createNative(lua_State* L, Control* parent, size_t position) override;
    void destroyNative() override { native.reset(); }
    void sync(lua_State* L) override;

    SplitViewDescriptor properties;
    std::unique_ptr<ISplitView> native;
};

} // namespace Luwow::Gui::ControlNode
