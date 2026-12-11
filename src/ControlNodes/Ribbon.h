#pragma once

#include "Control.h"
#include "Property.h"

namespace Luwow::Gui::ControlNode {

// Native tabs in a window, showing the page of the one selected, whose groups of controls it lays out. Its children are RibbonTabs.
class Ribbon : public Control {
public:
    static constexpr const char* TypeName = "Ribbon";
    static const std::vector<Property<Ribbon>>& GetProperties();
    // Made by the platform, as its kind of Ribbon
    static std::shared_ptr<Ribbon> create();

    const char* typeName() const override { return TypeName; }
    void pushHandle(lua_State* L) override;
    bool takesChildren() const override { return true; }
    bool acceptsChild(const Control& child) const override;
    const DefaultDescriptor* defaultDescriptor() const override { return &properties; }
    void readProperties(lua_State* L, int index) override;
    void sync(lua_State* L) override;
    // Its size changed, so its tabs' groups are laid out again
    void childrenChanged() override;

    RibbonDescriptor properties;

    // The platform's: the size of the area a page has below the tabs, which a tab lays its groups out in
    virtual void getPageSize(int& width, int& height) const = 0;

protected:
    // The platform's. Its tabs' pages are its own to place, as the platform puts them in it.
    // 0-based, kept within its tabs
    virtual void setSelected(int index) = 0;
    // 0-based, -1 while it has no tabs
    virtual int getSelected() const = 0;

    // For the platform
    // Another tab is selected, by the user or as tabs were put in or taken out
    void selectionChanged() { syncFromNative(*this); }
    // It was resized
    void resized() {
        if (alive) childrenChanged();
    }
};

// One of a ribbon's tabs, its Title on the tab, with a page its RibbonGroups are put on side by side from its left, as tall as the page
class RibbonTab : public Control {
public:
    static constexpr const char* TypeName = "RibbonTab";
    static const std::vector<Property<RibbonTab>>& GetProperties();
    // Made by the platform, as its kind of RibbonTab
    static std::shared_ptr<RibbonTab> create();

    const char* typeName() const override { return TypeName; }
    void pushHandle(lua_State* L) override;
    bool takesChildren() const override { return true; }
    bool acceptsChild(const Control& child) const override;
    void readProperties(lua_State* L, int index) override;
    void childrenChanged() override { layout(); }
    // Places its groups, each as wide as its controls
    void layout();

    RibbonTabDescriptor properties;

protected:
    // The platform's
    virtual void setTitle(const std::string& title) = 0;
};

// A native frame with its Title on a ribbon's page, holding controls laid out left to right at their Size from its
// top left inside, in order.
class RibbonGroup : public Control {
public:
    static constexpr const char* TypeName = "RibbonGroup";
    static const std::vector<Property<RibbonGroup>>& GetProperties();
    // Whether child is a control a group holds
    static bool holds(const Control& child);
    // Made by the platform, as its kind of RibbonGroup
    static std::shared_ptr<RibbonGroup> create();

    const char* typeName() const override { return TypeName; }
    void pushHandle(lua_State* L) override;
    bool takesChildren() const override { return true; }
    bool acceptsChild(const Control& child) const override { return holds(child); }
    void readProperties(lua_State* L, int index) override;
    // Its tab lays its groups out again, this one's width having changed
    void childrenChanged() override;
    // Places its controls in a group that tall, returning its width
    int arrange(int height);

    RibbonGroupDescriptor properties;

protected:
    // The platform's, for a frame like a Panel's
    virtual void setTitle(const std::string& title) = 0;
    // How far in from each of its edges the inside of its frame is, its title included at the top, in pixels
    virtual void getContentInset(int& left, int& top, int& right, int& bottom) const = 0;
};

} // namespace Luwow::Gui::ControlNode
