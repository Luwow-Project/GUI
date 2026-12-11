#pragma once

#include "ControlNodes/SplitView.h"

#include <gtkmm/paned.h>
#include <sigc++/connection.h>
#include <vector>

namespace Luwow::Gui {

// GTK's paned, with its panels in order as its first and second child
class SplitView final : public ControlNode::SplitView {
public:
    void createNative(Control* parent, size_t position) override;
    void destroyNative() override;
    void* getNativeHandle() const override { return paned->gobj(); }
    void setBounds(int left, int top, int width, int height) override;
    // A panel's area, put in at the index among its panes
    void insertPane(size_t index, Gtk::Widget& pane);
    // A pane whose widget is gone, which is only compared
    void removePane(Gtk::Widget* pane);

private:
    // Its properties have the minimums
    void setVertical(bool vertical) override;
    void setPosition(int position) override;
    void setMinimums(int first, int second) override;
    int getPosition() const override;

    // Puts the panes in as the paned's children, in order
    void arrange();
    // Gives the panes their minimums as their size requests
    void requestMinimums();
    // The position kept within the panes' minimums
    int clamped(int position) const;

    Gtk::Paned* paned = nullptr;
    // In order
    std::vector<Gtk::Widget*> panes;
    sigc::connection moved;
};

} // namespace Luwow::Gui
