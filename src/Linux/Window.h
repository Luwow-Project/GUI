#pragma once

#include "ControlNodes/Window.h"

#include <gtkmm/box.h>
#include <gtkmm/layout.h>
#include <gtkmm/window.h>
#include <sigc++/connection.h>
#include <memory>

namespace Luwow::Gui {

class Window final : public ControlNode::Window {
public:
    void createNative(Control* parent, size_t position) override;
    void destroyNative() override;
    void* getNativeHandle() const override;
    void setBounds(int left, int top, int width, int height) override;
    bool isOpen() const override { return open; }

    Gtk::Window* getGtkWindow() const { return gtkWindow.get(); }
    Gtk::Layout* getArea() const { return area; }
    void setMenuBar(Gtk::Widget& menuBar);

private:
    void show() override;
    void close() override;
    void setTitle(const std::string& title) override;
    void getBounds(int& left, int& top, int& width, int& height) const override;
    void getContentSize(int& width, int& height) const override;

    bool onDeleteEvent(GdkEventAny* event);
    bool onConfigureEvent(GdkEventConfigure* event);
    // Marks the window closed, ending the loop with the last shown one
    void markClosed();

    std::unique_ptr<Gtk::Window> gtkWindow;
    Gtk::Box* vbox = nullptr;
    Gtk::Layout* area = nullptr;
    sigc::connection deleteConnection;
    sigc::connection configureConnection;
    sigc::connection areaConnection;
    bool open = true;
    // Shown and not yet closed, one of the windows the loop runs for
    bool shown = false;
    // GTK moves and resizes when the window manager gets to it, so the bounds last set are kept until
    // the window reports the ones it has
    int left = 0;
    int top = 0;
    int width = 0;
    int height = 0;
};

// The layout a control's widget is put in: its parent's, a window's area or the layout a container's native handle is
Gtk::Layout* areaOf(Control& parent);
// Moves the widget in the layout it's in
void moveWidget(Gtk::Widget& widget, int left, int top);

// The main loop's count of shown windows. Closing the last one ends the loop, and a window that's never
// shown doesn't keep it running.
void windowShown();
void windowClosed();

} // namespace Luwow::Gui
