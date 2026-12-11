#pragma once

#include "Control.h"
#include "Property.h"

namespace Luwow::Gui {

// A native frame with its title in a window, which holds controls
class Panel final : public Control, public NativePanel {
public:
    static constexpr const char* TypeName = "Panel";
    static const std::vector<Property<Panel>>& GetProperties();
    // Whether child is a control a panel or a window holds
    static bool holds(const Control& child);

    const char* typeName() const override { return TypeName; }
    void pushHandle(lua_State* L) override;
    bool takesChildren() const override { return true; }
    bool acceptsChild(const Control& child) const override { return holds(child); }
    const DefaultDescriptor* defaultDescriptor() const override { return &properties; }
    void readProperties(lua_State* L, int index) override;

    template <typename H>
    static std::vector<typename H::MethodDef> Methods() {
        return {
            { "getContentInset", &H::template invoke<&Panel::getContentInsetMethod> },
        };
    }

    PanelDescriptor properties;

    // Its native control's, which the platform defines
    void createNative(Control* parent, size_t position) override;
    void destroyNative() override;
    void* getNativeHandle() const override;
    void setBounds(int left, int top, int width, int height) override;

    // The platform's
    void setTitle(const std::string& title);
    // How far in from each of its edges the inside of its frame is, its title included at the top, in pixels
    void getContentInset(int& left, int& top, int& right, int& bottom) const;

private:
    // panel:getContentInset()
    static int getContentInsetMethod(lua_State* L, Panel& panel);
};

} // namespace Luwow::Gui
