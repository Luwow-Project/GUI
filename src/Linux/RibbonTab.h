#pragma once

#include "ControlNodes/Ribbon.h"
#include "Panel.h"

#include <gtkmm/layout.h>

namespace Luwow::Gui {

class Ribbon;

// A ribbon tab's page, a layout its groups are put in, which the ribbon puts in its notebook
class RibbonTab final : public ControlNode::RibbonTab {
public:
    void createNative(Control* parent, size_t position) override;
    void destroyNative() override;
    void* getNativeHandle() const override { return page->gobj(); }

    Gtk::Layout* getPage() const { return page; }

private:
    void setTitle(const std::string& title) override;

    Ribbon* ribbon = nullptr;
    Gtk::Layout* page = nullptr;
};

// A frame like a Panel's on a ribbon tab's page
class RibbonGroup final : public ControlNode::RibbonGroup {
public:
    void createNative(Control* parent, size_t position) override;
    void destroyNative() override { frame.destroy(); }
    void* getNativeHandle() const override { return frame.getArea()->gobj(); }
    void setBounds(int left, int top, int width, int height) override { frame.setBounds(left, top, width, height); }

private:
    void setTitle(const std::string& title) override { frame.setTitle(title); }
    void getContentInset(int& left, int& top, int& right, int& bottom) const override {
        frame.getContentInset(left, top, right, bottom);
    }

    PanelFrame frame;
};

} // namespace Luwow::Gui
