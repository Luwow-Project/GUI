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
    // Made by the platform, as its kind of Panel
    static std::shared_ptr<Panel> create();

    const char* typeName() const override { return TypeName; }
    void pushHandle(lua_State* L) override;
    bool takesChildren() const override { return true; }
    bool acceptsChild(const Control& child) const override { return holds(child); }
    const DefaultDescriptor* defaultDescriptor() const override { return &properties; }
    void readProperties(lua_State* L, int index) override;

    PanelDescriptor properties;

    template <typename H>
    static std::vector<typename H::MethodDef> Methods() {
        return {
            { "getContentInset", &H::template invoke<&Panel::getContentInsetMethod> },
        };
    }

protected:
    // The platform's
    virtual void setTitle(const std::string& title) = 0;
    // How far in from each of its edges the inside of its frame is, its title included at the top, in pixels
    virtual void getContentInset(int& left, int& top, int& right, int& bottom) const = 0;

private:
    // panel:getContentInset()
    static int getContentInsetMethod(lua_State* L, Panel& panel);
};

} // namespace Luwow::Gui::ControlNode
