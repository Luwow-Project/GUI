#include "SplitView.h"
#include "Window.h"

#include <algorithm>

namespace Luwow::Gui {

namespace {

// Gives the panes their minimums as their size requests, along the paned only, -1 leaving the other way to the paned
void requestMinimums(SplitView& split) {
    bool vertical = split.paned->get_orientation() == Gtk::ORIENTATION_VERTICAL;
    for (size_t i = 0; i < split.panes.size() && i < 2; ++i) {
        int minimum = std::max(0, i == 0 ? split.properties.MinimumFirst : split.properties.MinimumSecond);
        if (vertical) split.panes[i]->set_size_request(-1, minimum);
        else split.panes[i]->set_size_request(minimum, -1);
    }
}

// The position kept within the panes' minimums along the paned, its allocated length once it's laid out and its Size
// before, once it has either
int clamped(const SplitView& split, int position) {
    bool vertical = split.paned->get_orientation() == Gtk::ORIENTATION_VERTICAL;
    int length = 0;
    if (split.paned->get_mapped()) {
        length = vertical ? split.paned->get_allocated_height() : split.paned->get_allocated_width();
    } else {
        int width = -1;
        int height = -1;
        split.paned->get_size_request(width, height);
        length = vertical ? height : width;
    }
    if (length <= 0 || split.panes.size() < 2) return position;
    int handle = 0;
    gtk_widget_style_get(GTK_WIDGET(split.paned->gobj()), "handle-size", &handle, nullptr);
    int available = std::max(0, length - handle);
    int lowest = std::min(std::max(0, split.properties.MinimumFirst), available);
    int highest = std::max(lowest, available - std::max(0, split.properties.MinimumSecond));
    return std::clamp(position, lowest, highest);
}

// Puts the panes in as the paned's children, in order. The first keeps its size as the paned is resized and the second
// takes the rest. Neither shrinks below its size request, its minimum. They're held while they're taken out, which
// would otherwise destroy them.
void arrange(SplitView& split) {
    std::vector<Gtk::Widget*> held;
    for (Gtk::Widget* pane : split.panes) {
        if (pane->get_parent() != split.paned) continue;
        pane->reference();
        held.push_back(pane);
        split.paned->remove(*pane);
    }
    if (split.panes.size() > 0) split.paned->pack1(*split.panes[0], false, false);
    if (split.panes.size() > 1) split.paned->pack2(*split.panes[1], true, false);
    requestMinimums(split);
    for (Gtk::Widget* pane : held) pane->unreference();
}

} // namespace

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

void* SplitView::getNativeHandle() const {
    return paned->gobj();
}

void SplitView::setVertical(bool vertical) {
    paned->set_orientation(vertical ? Gtk::ORIENTATION_VERTICAL : Gtk::ORIENTATION_HORIZONTAL);
    requestMinimums(*this);
}

void SplitView::setMinimums(int first, int second) {
    (void)first;
    (void)second;
    requestMinimums(*this);
    if (paned->property_position_set()) setPosition(paned->get_position());
}

// 0 gives GTK the position back to choose. GTK keeps it within the panes' minimums only as it lays the paned out, so
// it's kept within them here at once, as on the other platforms.
void SplitView::setPosition(int position) {
    if (position > 0) paned->set_position(clamped(*this, position));
    else paned->property_position_set() = false;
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

void insertPane(SplitView& split, size_t index, Gtk::Widget& pane) {
    split.panes.insert(split.panes.begin() + (std::ptrdiff_t)std::min(index, split.panes.size()), &pane);
    arrange(split);
}

// Its widget is already out of the paned
void removePane(SplitView& split, Gtk::Widget* pane) {
    split.panes.erase(std::remove(split.panes.begin(), split.panes.end(), pane), split.panes.end());
    arrange(split);
}

} // namespace Luwow::Gui
