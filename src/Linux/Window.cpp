#include "Window.h"

#include <gdk/gdk.h>
#ifdef GDK_WINDOWING_X11
#include <gdk/gdkx.h>
#endif

namespace Luwow::Gui {
namespace {

// Whether windows can be placed and their places read. Wayland gives neither.
bool positionsKnown() {
#ifdef GDK_WINDOWING_X11
    return GDK_IS_X11_DISPLAY(gdk_display_get_default());
#else
    return false;
#endif
}

} // namespace

std::shared_ptr<ControlNode::Window> ControlNode::Window::create() {
    return std::make_shared<Gui::Window>();
}

Gtk::Layout* areaOf(Control& parent) {
    if (auto* window = dynamic_cast<Window*>(&parent)) return window->getArea();
    return Glib::wrap(GTK_LAYOUT(parent.getNativeHandle()));
}

void moveWidget(Gtk::Widget& widget, int left, int top) {
    if (auto* layout = dynamic_cast<Gtk::Layout*>(widget.get_parent())) layout->move(widget, left, top);
}

void Window::createNative(Control* parent, size_t position) {
    (void)parent;
    (void)position;
    left = properties.Left;
    top = properties.Top;
    width = properties.Width;
    height = properties.Height;

    gtkWindow = std::make_unique<Gtk::Window>();
    gtkWindow->set_title(properties.Title);
    if (width > 0 && height > 0) {
        gtkWindow->set_default_size(width, height);
    } else {
        gtkWindow->get_size(width, height);
    }
    gtkWindow->move(left, top);

    // The menu bar sits above the controls' area, so button coordinates are client
    // coordinates below the menu, matching the Win32 client area.
    vbox = Gtk::manage(new Gtk::Box(Gtk::ORIENTATION_VERTICAL, 0));
    area = Gtk::manage(new Gtk::Layout());
    vbox->pack_start(*area, true, true, 0);
    area->show();
    vbox->show();
    gtkWindow->add(*vbox);

    deleteConnection = gtkWindow->signal_delete_event().connect(sigc::mem_fun(*this, &Window::onDeleteEvent));
    configureConnection = gtkWindow->signal_configure_event().connect(sigc::mem_fun(*this, &Window::onConfigureEvent), false);
    areaConnection = area->signal_size_allocate().connect([this](Gtk::Allocation&) {
        if (open) boundsChanged();
    });
    opened();
}

void Window::destroyNative() {
    deleteConnection.disconnect();
    configureConnection.disconnect();
    areaConnection.disconnect();
    markClosed();
    gtkWindow.reset();
    vbox = nullptr;
    area = nullptr;
}

void Window::markClosed() {
    if (!open) {
        return;
    }
    open = false;
    if (shown) {
        shown = false;
        windowClosed();
        closed();
    }
}

bool Window::onDeleteEvent(GdkEventAny* event) {
    (void)event;
    close();
    return true;
}

// Moved or resized, by the user, the window manager or setBounds
bool Window::onConfigureEvent(GdkEventConfigure* event) {
    (void)event;
    if (!open) {
        return false;
    }
    if (positionsKnown()) {
        gtkWindow->get_position(left, top);
    }
    gtkWindow->get_size(width, height);
    boundsChanged();
    return false;
}

void Window::show() {
    if (!open) {
        return;
    }
    if (!shown) {
        shown = true;
        windowShown();
    }
    gtkWindow->show();
    gtkWindow->present();
    // Window managers place a new window themselves, so it's put back where it was asked to be
    gtkWindow->move(left, top);
}

// The window is hidden and stays until its Control goes, its widgets with it
void Window::close() {
    if (!open) {
        return;
    }
    gtkWindow->hide();
    markClosed();
}

void* Window::getNativeHandle() const {
    return gtkWindow ? gtkWindow->gobj() : nullptr;
}

void Window::setTitle(const std::string& title) {
    if (open) gtkWindow->set_title(title);
}

// The position is the frame's top left, and the size the content's
void Window::setBounds(int left, int top, int width, int height) {
    if (!open) {
        return;
    }
    this->left = left;
    this->top = top;
    gtkWindow->move(left, top);
    if (width > 0 && height > 0) {
        this->width = width;
        this->height = height;
        gtkWindow->resize(width, height);
    }
}

void Window::getBounds(int& left, int& top, int& width, int& height) const {
    if (!open) {
        return;
    }
    left = this->left;
    top = this->top;
    width = this->width;
    height = this->height;
}

// The area's once it's shown, and the window's size until then
void Window::getContentSize(int& width, int& height) const {
    if (open && area->get_mapped()) {
        width = area->get_allocated_width();
        height = area->get_allocated_height();
        return;
    }
    width = this->width;
    height = this->height;
}

void Window::setMenuBar(Gtk::Widget& menuBar) {
    vbox->pack_start(menuBar, false, false, 0);
    vbox->reorder_child(menuBar, 0);
    menuBar.show();
}

} // namespace Luwow::Gui
