#pragma once

#include "Control.h"
#include "Property.h"

namespace Luwow::Gui::ControlNode {

// Native tabs in a window, showing the page of the one selected, whose groups of controls it lays out. Its children are RibbonTabs.
class Ribbon : public Control {
public:
    static constexpr const char* TypeName = "Ribbon";
    static const std::vector<Property<Ribbon>>& GetProperties();

    using Control::Control;
    const char* typeName() const override { return TypeName; }
    void pushHandle(lua_State* L) override;
    bool takesChildren() const override { return true; }
    bool acceptsChild(const Control& child) const override;
    const DefaultDescriptor* defaultDescriptor() const override { return &properties; }
    void readProperties(lua_State* L, int index) override;
    void createNative(lua_State* L, Control* parent, size_t position) override;
    void destroyNative() override { native.reset(); }
    void sync(lua_State* L) override;
    // Its size changed, so its tabs' groups are laid out again
    void childrenChanged() override;

    RibbonDescriptor properties;
    std::unique_ptr<IRibbon> native;
};

// One of a ribbon's tabs, its Title on the tab, with a page its RibbonGroups are put on side by side from its left, as tall as the page
class RibbonTab : public Control {
public:
    static constexpr const char* TypeName = "RibbonTab";
    static const std::vector<Property<RibbonTab>>& GetProperties();

    using Control::Control;
    const char* typeName() const override { return TypeName; }
    void pushHandle(lua_State* L) override;
    bool takesChildren() const override { return true; }
    bool acceptsChild(const Control& child) const override;
    void readProperties(lua_State* L, int index) override;
    void createNative(lua_State* L, Control* parent, size_t position) override;
    void destroyNative() override;
    void childrenChanged() override { layout(); }
    // Places its groups, each as wide as its controls
    void layout();

    RibbonTabDescriptor properties;
    std::unique_ptr<IRibbonTab> native;
};

// A native frame with its Title on a ribbon's page, holding controls laid out left to right at their Size from its
// top left inside, in order.
class RibbonGroup : public Control {
public:
    static constexpr const char* TypeName = "RibbonGroup";
    static const std::vector<Property<RibbonGroup>>& GetProperties();
    // Whether child is a control a group holds
    static bool holds(const Control& child);

    using Control::Control;
    const char* typeName() const override { return TypeName; }
    void pushHandle(lua_State* L) override;
    bool takesChildren() const override { return true; }
    bool acceptsChild(const Control& child) const override { return holds(child); }
    void readProperties(lua_State* L, int index) override;
    void createNative(lua_State* L, Control* parent, size_t position) override;
    void destroyNative() override { native.reset(); }
    // Its tab lays its groups out again, this one's width having changed
    void childrenChanged() override;
    // Places its controls in a group that tall, returning its width
    int arrange(int height);

    RibbonGroupDescriptor properties;
    std::unique_ptr<IPanel> native;
};

} // namespace Luwow::Gui::ControlNode
