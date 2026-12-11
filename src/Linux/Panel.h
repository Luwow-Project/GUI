#pragma once

#include "ControlNodes/Panel.h"

#include <gtkmm/frame.h>
#include <gtkmm/layout.h>
#include <sigc++/connection.h>

namespace Luwow::Gui {

// A Panel's or a RibbonGroup's native frame: a layout their controls are put in, under a frame drawing its border and
// title
class PanelFrame {
public:
    // In parent's layout at the bounds, or for a split view's pane, for the split view to put in
    void create(Control& parent, const std::string& title, int left, int top, int width, int height);
    void destroy();
    Gtk::Layout* getArea() const { return area; }
    void setTitle(const std::string& title);
    void setBounds(int left, int top, int width, int height);
    // How far in from each of its edges the inside of its frame is, its title included at the top, in pixels
    void getContentInset(int& left, int& top, int& right, int& bottom) const;

    // One of a split view's panes, which the split view places
    bool inSplit = false;

private:
    Gtk::Layout* area = nullptr;
    Gtk::Frame* frame = nullptr;
    sigc::connection resized;
};

class Panel final : public ControlNode::Panel {
public:
    void createNative(Control* parent, size_t position) override;
    void destroyNative() override;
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
