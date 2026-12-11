#include "SplitView.h"
#include "Window.h"

#include <algorithm>

namespace Luwow::Gui {

std::shared_ptr<ControlNode::SplitView> ControlNode::SplitView::create() {
    return std::make_shared<Gui::SplitView>();
}

void SplitView::createNative(Control* parent, size_t position) {
    (void)position;
    paned = Gtk::manage(new Gtk::Paned(properties.Vertical ? Gtk::ORIENTATION_VERTICAL : Gtk::ORIENTATION_HORIZONTAL));
    if (properties.DividerPosition > 0) paned->set_position(properties.DividerPosition);
    if (properties.Width > 0 && properties.Height > 0) {
        paned->set_size_request(properties.Width, properties.Height);
    }
    areaOf(*parent)->put(*paned, properties.Left, properties.Top);
    paned->show();

    moved = paned->property_position().signal_changed().connect([this] { positionChanged(); });
}

void SplitView::destroyNative() {
    moved.disconnect();
    delete paned;
    panes.clear();
}

void SplitView::setVertical(bool vertical) {
    paned->set_orientation(vertical ? Gtk::ORIENTATION_VERTICAL : Gtk::ORIENTATION_HORIZONTAL);
    requestMinimums();
}

void SplitView::setMinimums(int first, int second) {
    (void)first;
    (void)second;
    requestMinimums();
    if (paned->property_position_set()) setPosition(paned->get_position());
}

// Along the paned only, -1 leaving the other way to the paned
void SplitView::requestMinimums() {
    bool vertical = paned->get_orientation() == Gtk::ORIENTATION_VERTICAL;
    for (size_t i = 0; i < panes.size() && i < 2; ++i) {
        int minimum = std::max(0, i == 0 ? properties.MinimumFirst : properties.MinimumSecond);
        if (vertical) panes[i]->set_size_request(-1, minimum);
        else panes[i]->set_size_request(minimum, -1);
    }
}

// 0 gives GTK the position back to choose. GTK keeps it within the panes' minimums only as it lays the paned out, so
// it's kept within them here at once, as on the other platforms.
void SplitView::setPosition(int position) {
    if (position > 0) paned->set_position(clamped(position));
    else paned->property_position_set() = false;
}

// Within the panes' minimums along the paned, its allocated length once it's laid out and its Size before, once
// it has either
int SplitView::clamped(int position) const {
    bool vertical = paned->get_orientation() == Gtk::ORIENTATION_VERTICAL;
    int length = 0;
    if (paned->get_mapped()) {
        length = vertical ? paned->get_allocated_height() : paned->get_allocated_width();
    } else {
        int width = -1;
        int height = -1;
        paned->get_size_request(width, height);
        length = vertical ? height : width;
    }
    if (length <= 0 || panes.size() < 2) return position;
    int handle = 0;
    gtk_widget_style_get(GTK_WIDGET(paned->gobj()), "handle-size", &handle, nullptr);
    int available = std::max(0, length - handle);
    int lowest = std::min(std::max(0, properties.MinimumFirst), available);
    int highest = std::max(lowest, available - std::max(0, properties.MinimumSecond));
    return std::clamp(position, lowest, highest);
}

int SplitView::getPosition() const {
    return paned->get_position();
}

void SplitView::setBounds(int left, int top, int width, int height) {
    moveWidget(*paned, left, top);
    if (width > 0 && height > 0) {
        paned->set_size_request(width, height);
    }
}

void SplitView::insertPane(size_t index, Gtk::Widget& pane) {
    panes.insert(panes.begin() + (std::ptrdiff_t)std::min(index, panes.size()), &pane);
    arrange();
}

// Its widget is already out of the paned
void SplitView::removePane(Gtk::Widget* pane) {
    panes.erase(std::remove(panes.begin(), panes.end(), pane), panes.end());
    arrange();
}

// The first keeps its size as the paned is resized and the second takes the rest. Neither shrinks below its size
// request, its minimum. They're held while they're taken out, which would otherwise destroy them.
void SplitView::arrange() {
    std::vector<Gtk::Widget*> held;
    for (Gtk::Widget* pane : panes) {
        if (pane->get_parent() != paned) continue;
        pane->reference();
        held.push_back(pane);
        paned->remove(*pane);
    }
    if (panes.size() > 0) paned->pack1(*panes[0], false, false);
    if (panes.size() > 1) paned->pack2(*panes[1], true, false);
    requestMinimums();
    for (Gtk::Widget* pane : held) pane->unreference();
}

} // namespace Luwow::Gui
