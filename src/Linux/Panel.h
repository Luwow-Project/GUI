#pragma once

#include "IGuiModule.h"

#include <gtkmm/frame.h>
#include <gtkmm/layout.h>
#include <sigc++/connection.h>

namespace Luwow::Gui {

class Window;

// A layout its controls are put in, under a frame drawing its border and title
class Panel : public IPanel {
public:
    Panel(const PanelDescriptor& descriptor, IControl* parent);
    ~Panel() override;
    void* getNativeHandle() const override { return area->gobj(); }

    void setTitle(const std::string& title) override;
    void setBounds(int left, int top, int width, int height) override;
    void getContentInset(int& left, int& top, int& right, int& bottom) const override;

    Window* getWindow() const { return window; }
    Gtk::Layout* getArea() const { return area; }

private:
    Window* window = nullptr;
    Gtk::Layout* area = nullptr;
    Gtk::Frame* frame = nullptr;
    std::string title;
    // One of a split view's panes, which the split view places
    bool inSplit = false;
    sigc::connection resized;
};

} // namespace Luwow::Gui
