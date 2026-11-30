#include "Panel.h"
#include "Window.h"
#include "SplitView.h"
#include "Ribbon.h"
#include "RibbonTab.h"

#include <algorithm>
#include <stdexcept>

namespace Luwow::Gui {

Window* windowOf(IControl* parent) {
    if (auto* window = dynamic_cast<Window*>(parent)) return window;
    if (auto* panel = dynamic_cast<Panel*>(parent)) return panel->getWindow();
    if (auto* split = dynamic_cast<SplitView*>(parent)) return split->getWindow();
    if (auto* ribbon = dynamic_cast<Ribbon*>(parent)) return ribbon->getWindow();
    if (auto* tab = dynamic_cast<RibbonTab*>(parent)) return tab->getWindow();
    throw std::runtime_error("A control's parent must be a Window, a Panel, a SplitView, a Ribbon or a ribbon tab");
}

Gtk::Layout* areaOf(IControl* parent) {
    if (auto* panel = dynamic_cast<Panel*>(parent)) return panel->getArea();
    if (auto* tab = dynamic_cast<RibbonTab*>(parent)) return tab->getPage();
    return windowOf(parent)->getArea();
}

void moveWidget(Gtk::Widget& widget, int left, int top) {
    if (auto* layout = dynamic_cast<Gtk::Layout*>(widget.get_parent())) layout->move(widget, left, top);
}

// The frame is the area's first child, so the controls put in after it are drawn over it. A split view's pane is put
// in by the split view, and its frame follows the size the split view gives it.
Panel::Panel(const PanelDescriptor& descriptor, IControl* parent) {
    window = windowOf(parent);
    inSplit = dynamic_cast<SplitView*>(parent) != nullptr;

    area = Gtk::manage(new Gtk::Layout());
    frame = Gtk::manage(new Gtk::Frame());
    setTitle(descriptor.Title);
    area->put(*frame, 0, 0);
    if (inSplit) {
        resized = area->signal_size_allocate().connect([this](Gtk::Allocation& allocation) {
            frame->set_size_request(allocation.get_width(), allocation.get_height());
        });
    } else {
        setBounds(descriptor.Left, descriptor.Top, descriptor.Width, descriptor.Height);
        areaOf(parent)->put(*area, descriptor.Left, descriptor.Top);
    }
    frame->show();
    area->show();
}

Panel::~Panel() {
    resized.disconnect();
    delete area;
}

void Panel::setTitle(const std::string& title) {
    this->title = title;
    if (title.empty()) frame->unset_label();
    else frame->set_label(title);
}

void Panel::getContentInset(int& left, int& top, int& right, int& bottom) const {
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

    GtkWidget* label = gtk_frame_get_label_widget(GTK_FRAME(widget));
    if (label && !title.empty()) {
        GtkRequisition size = {};
        gtk_widget_get_preferred_size(label, &size, nullptr);
        top = std::max(size.height, size.height / 2 + top);
    }
    top += frameTop;
}

void Panel::setBounds(int left, int top, int width, int height) {
    if (inSplit) return;
    moveWidget(*area, left, top);
    if (width > 0 && height > 0) {
        area->set_size_request(width, height);
        frame->set_size_request(width, height);
    }
}

} // namespace Luwow::Gui
