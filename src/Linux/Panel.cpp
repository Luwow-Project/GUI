#include "ControlNodes/Panel.h"
#include "Window.h"
#include "SplitView.h"

#include <gtkmm/frame.h>
#include <gtkmm/layout.h>
#include <algorithm>

namespace Luwow::Gui {

// PanelFrame

// The frame is the area's first child, so the controls put in after it are drawn over it. A split view's pane is put
// in by the split view, and its frame follows the size the split view gives it.
void PanelFrame::create(Control& parent, const std::string& title, int left, int top, int width, int height) {
    area = Gtk::manage(new Gtk::Layout());
    frame = Gtk::manage(new Gtk::Frame());
    setTitle(title);
    area->put(*frame, 0, 0);
    if (inSplit) {
        resized = area->signal_size_allocate().connect([this](Gtk::Allocation& allocation) {
            frame->set_size_request(allocation.get_width(), allocation.get_height());
        });
    } else {
        setBounds(left, top, width, height);
        areaOf(parent)->put(*area, left, top);
    }
    frame->show();
    area->show();
}

void PanelFrame::destroy() {
    resized.disconnect();
    delete area;
}

void PanelFrame::setTitle(const std::string& title) {
    if (title.empty()) frame->unset_label();
    else frame->set_label(title);
}

void PanelFrame::getContentInset(int& left, int& top, int& right, int& bottom) const {
    GtkWidget* widget = GTK_WIDGET(frame->gobj());
    GtkStyleContext* frameStyle = gtk_widget_get_style_context(widget);
    GtkWidgetPath* path = gtk_widget_path_copy(gtk_widget_get_path(widget));
    gtk_widget_path_append_type(path, G_TYPE_NONE);
    gtk_widget_path_iter_set_object_name(path, -1, "border");
    GtkStyleContext* lineStyle = gtk_style_context_new();
    gtk_style_context_set_path(lineStyle, path);
    gtk_style_context_set_parent(lineStyle, frameStyle);
    gtk_widget_path_unref(path);

    GtkBorder sides[4] = {};
    gtk_style_context_get_border(frameStyle, GTK_STATE_FLAG_NORMAL, &sides[0]);
    gtk_style_context_get_padding(frameStyle, GTK_STATE_FLAG_NORMAL, &sides[1]);
    gtk_style_context_get_border(lineStyle, GTK_STATE_FLAG_NORMAL, &sides[2]);
    gtk_style_context_get_padding(lineStyle, GTK_STATE_FLAG_NORMAL, &sides[3]);
    g_object_unref(lineStyle);
    left = top = right = bottom = 0;
    int frameTop = 0;
    for (int i = 0; i < 4; ++i) {
        left += sides[i].left;
        right += sides[i].right;
        bottom += sides[i].bottom;
        (i < 2 ? frameTop : top) += sides[i].top;
    }

    // Its label is gone while its title is empty
    if (GtkWidget* label = gtk_frame_get_label_widget(GTK_FRAME(widget))) {
        GtkRequisition size = {};
        gtk_widget_get_preferred_size(label, &size, nullptr);
        top = std::max(size.height, size.height / 2 + top);
    }
    top += frameTop;
}

void PanelFrame::setBounds(int left, int top, int width, int height) {
    if (inSplit) return;
    moveWidget(*area, left, top);
    if (width > 0 && height > 0) {
        area->set_size_request(width, height);
        frame->set_size_request(width, height);
    }
}

// Panel

// A split view's panel is one of its panes
void Panel::createNative(Control* parent, size_t position) {
    auto* split = dynamic_cast<SplitView*>(parent);
    frame.inSplit = split != nullptr;
    frame.create(*parent, properties.Title, properties.Left, properties.Top, properties.Width, properties.Height);
    if (split) insertPane(*split, position, *frame.getArea());
}

void Panel::destroyNative() {
    Gtk::Widget* pane = frame.getArea();
    frame.destroy();
    auto* split = dynamic_cast<SplitView*>(parent);
    if (split && split->created) removePane(*split, pane);
}

void* Panel::getNativeHandle() const {
    return frame.getArea()->gobj();
}

void Panel::setBounds(int left, int top, int width, int height) {
    frame.setBounds(left, top, width, height);
}

void Panel::setTitle(const std::string& title) {
    frame.setTitle(title);
}

void Panel::getContentInset(int& left, int& top, int& right, int& bottom) const {
    frame.getContentInset(left, top, right, bottom);
}

} // namespace Luwow::Gui
