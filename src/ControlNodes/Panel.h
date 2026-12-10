#pragma once

#include "Control.h"
#include "Property.h"

namespace Luwow::Gui::ControlNode {

// A native frame with its title in a window, which holds controls
class Panel : public Control {
public:
    static constexpr const char* TypeName = "Panel";
    static const std::vector<Property<Panel>>& GetProperties();
    // Whether child is a control a panel or a window holds
    static bool holds(const Control& child);

    using Control::Control;
    const char* typeName() const override { return TypeName; }
    void pushHandle(lua_State* L) override;
    bool takesChildren() const override { return true; }
    bool acceptsChild(const Control& child) const override { return holds(child); }
    const DefaultDescriptor* defaultDescriptor() const override { return &properties; }
    void readProperties(lua_State* L, int index) override;
    void createNative(lua_State* L, Control* parent, size_t position) override;
    void destroyNative() override;

    PanelDescriptor properties;
    std::unique_ptr<IPanel> native;

    template <typename H>
    static std::vector<typename H::MethodDef> Methods() {
        return {
            { "getContentInset", &H::template invoke<&Panel::getContentInset> },
        };
    }

private:
    // panel:getContentInset()
    static int getContentInset(lua_State* L, Panel& panel);
};

} // namespace Luwow::Gui::ControlNode
