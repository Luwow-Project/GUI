#pragma once

#include "Control.h"
#include "Property.h"

namespace Luwow::Gui {

// Native tabs in a window, showing the page of the one selected, whose groups of controls it lays out. Its children are RibbonTabs.
class Ribbon final : public Control, public NativeRibbon {
public:
    static constexpr const char* TypeName = "Ribbon";
    static const std::vector<Property<Ribbon>>& GetProperties();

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

    // Its native control's, which the platform defines
    void createNative(Control* parent, size_t position) override;
    void destroyNative() override;
    void* getNativeHandle() const override;
    void setBounds(int left, int top, int width, int height) override;

    // The platform's. Its tabs' pages are its own to place, as the platform puts them in it.
    // The size of the area a page has below the tabs, which a tab lays its groups out in
    void getPageSize(int& width, int& height) const;
    // 0-based, kept within its tabs
    void setSelected(int index);
    // 0-based, -1 while it has no tabs
    int getSelected() const;

    // For the platform
    // Another tab is selected, by the user or as tabs were put in or taken out
    void selectionChanged() { syncFromNative(*this); }
    // It was resized
    void resized() {
        if (alive) childrenChanged();
    }
};

// One of a ribbon's tabs, its Title on the tab, with a page its RibbonGroups are put on side by side from its left, as tall as the page
class RibbonTab final : public Control, public NativeRibbonTab {
public:
    static constexpr const char* TypeName = "RibbonTab";
    static const std::vector<Property<RibbonTab>>& GetProperties();

    const char* typeName() const override { return TypeName; }
    void pushHandle(lua_State* L) override;
    bool takesChildren() const override { return true; }
    bool acceptsChild(const Control& child) const override;
    void readProperties(lua_State* L, int index) override;
    void childrenChanged() override { layout(); }
    // Places its groups, each as wide as its controls
    void layout();

    RibbonTabDescriptor properties;

    // Its native control's, which the platform defines
    void createNative(Control* parent, size_t position) override;
    void destroyNative() override;
    void* getNativeHandle() const override;

    // The platform's
    void setTitle(const std::string& title);
};

// A native frame with its Title on a ribbon's page, holding controls laid out left to right at their Size from its
// top left inside, in order.
class RibbonGroup final : public Control, public NativeRibbonGroup {
public:
    static constexpr const char* TypeName = "RibbonGroup";
    static const std::vector<Property<RibbonGroup>>& GetProperties();
    // Whether child is a control a group holds
    static bool holds(const Control& child);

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

    // Its native control's, which the platform defines
    void createNative(Control* parent, size_t position) override;
    void destroyNative() override;
    void* getNativeHandle() const override;
    void setBounds(int left, int top, int width, int height) override;

    // The platform's, for a frame like a Panel's
    void setTitle(const std::string& title);
    // How far in from each of its edges the inside of its frame is, its title included at the top, in pixels
    void getContentInset(int& left, int& top, int& right, int& bottom) const;
};

} // namespace Luwow::Gui
