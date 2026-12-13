#pragma once

#include "Control.h"
#include "Property.h"

namespace Luwow::Gui {

// Two Panels side by side, or one above the other when its Orientation is Vertical, with a divider between them that
// the user drags, resizing both.
class SplitView final : public Control, public NativeSplitView {
public:
    static constexpr const char* TypeName = "SplitView";
    static const std::vector<Property<SplitView>>& GetProperties();

    const char* typeName() const override { return TypeName; }
    void pushHandle(lua_State* L) override;
    bool takesChildren() const override { return true; }
    bool acceptsChild(const Control& child) const override;
    std::string refuseChild(const Control& child) const override;
    const DefaultDescriptor* defaultDescriptor() const override { return &properties; }
    void readProperties(lua_State* L, int index) override;
    void sync(lua_State* L) override;

    SplitViewDescriptor properties;

    // Its native control's, which the platform defines
    void createNative(Control* parent, size_t position) override;
    void destroyNative() override;
    void* getNativeHandle() const override;
    void setBounds(int left, int top, int width, int height) override;

    // The platform's. Its panels are its own to place, as the platform puts them in it.
    void setVertical(bool vertical);
    // 0 for the platform's
    void setPosition(int position);
    // The least length along it each panel is given, so the divider can't be dragged or set past them. The first's
    // wins when there isn't room for both.
    void setMinimums(int first, int second);
    int getPosition() const;

    // For the platform: the divider moved, as the user dragged it or the split view was laid out
    void positionChanged() { syncFromNative(*this); }
};

} // namespace Luwow::Gui
