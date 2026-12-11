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
    // Made by the platform, as its kind of SplitView
    static std::shared_ptr<SplitView> create();

    const char* typeName() const override { return TypeName; }
    void pushHandle(lua_State* L) override;
    bool takesChildren() const override { return true; }
    bool acceptsChild(const Control& child) const override;
    std::string refuseChild(const Control& child) const override;
    const DefaultDescriptor* defaultDescriptor() const override { return &properties; }
    void readProperties(lua_State* L, int index) override;
    void sync(lua_State* L) override;

    SplitViewDescriptor properties;

protected:
    // The platform's. Its panels are its own to place, as the platform puts them in it.
    virtual void setVertical(bool vertical) = 0;
    // 0 for the platform's
    virtual void setPosition(int position) = 0;
    // The least length along it each panel is given, so the divider can't be dragged or set past them. The first's
    // wins when there isn't room for both.
    virtual void setMinimums(int first, int second) = 0;
    virtual int getPosition() const = 0;

    // For the platform: the divider moved, as the user dragged it or the split view was laid out
    void positionChanged() { syncFromNative(*this); }
};

} // namespace Luwow::Gui::ControlNode
