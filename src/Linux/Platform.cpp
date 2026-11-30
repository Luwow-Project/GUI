#include "GuiModule.h"
#include "ControlNodes/Control.h"

#include <glib.h>
#include <gtk/gtk.h>
#include <gtkmm/main.h>
#include <glibmm/main.h>
#include <algorithm>
#include <stdexcept>
#include <string>
#include <vector>

#if defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wdeprecated-declarations"
#endif

namespace Luwow::Gui {

namespace {

// Leaked on purpose. Gtk::Main is the gtkmm 3 init object, and destroying it
// during static teardown shuts GTK down while script windows are still alive.
Gtk::Main* gtkMain = nullptr;

// A call another thread posted, run by the main loop
gboolean runMainThreadCall(gpointer data) {
    auto* call = static_cast<std::shared_ptr<MainThreadCall>*>(data);
    (*call)->run();
    delete call;
    return G_SOURCE_REMOVE;
}

GtkWidget* placedWidget(void* handle) {
    GtkWidget* widget = static_cast<GtkWidget*>(handle);
    for (GtkWidget* placed = widget; GtkWidget* parent = gtk_widget_get_parent(placed); placed = parent) {
        if (GTK_IS_LAYOUT(parent) || GTK_IS_PANED(parent)) return placed;
    }
    return widget;
}

} // namespace

void setNativeVisible(void* handle, bool visible) {
    if (handle) gtk_widget_set_visible(placedWidget(handle), visible);
}

void setNativeEnabled(void* handle, bool enabled) {
    if (handle) gtk_widget_set_sensitive(placedWidget(handle), enabled);
}

// Its style's font-size, which the widgets in it, such as a scrolled window's text view, take too. The style it's
// given is kept on it, to be replaced.
void setNativeTextSize(void* handle, int size) {
    if (!handle) return;
    GtkWidget* widget = placedWidget(handle);
    GtkStyleContext* style = gtk_widget_get_style_context(widget);
    if (auto* previous = static_cast<GtkStyleProvider*>(g_object_get_data(G_OBJECT(widget), "luwow-text-size"))) {
        gtk_style_context_remove_provider(style, previous);
    }
    GtkCssProvider* provider = nullptr;
    if (size > 0) {
        provider = gtk_css_provider_new();
        std::string css = "* { font-size: " + std::to_string(size) + "px; }";
        gtk_css_provider_load_from_data(provider, css.c_str(), -1, nullptr);
        gtk_style_context_add_provider(style, GTK_STYLE_PROVIDER(provider), GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
    }
    g_object_set_data_full(G_OBJECT(widget), "luwow-text-size", provider, g_object_unref);
}

void setNativeStacking(const std::vector<void*>& handles) {
    std::vector<GtkWidget*> backToFront;
    for (auto it = handles.rbegin(); it != handles.rend(); ++it) backToFront.push_back(placedWidget(*it));
    GtkWidget* parent = gtk_widget_get_parent(backToFront.front());
    if (!GTK_IS_LAYOUT(parent)) return;
    GtkContainer* layout = GTK_CONTAINER(parent);

    std::vector<GtkWidget*> drawn;
    GList* children = gtk_container_get_children(layout);
    for (GList* child = children; child; child = child->next) drawn.push_back(static_cast<GtkWidget*>(child->data));
    g_list_free(children);
    size_t kept = 0;
    auto at = drawn.begin();
    while (kept < backToFront.size() && (at = std::find(at, drawn.end(), backToFront[kept])) != drawn.end()) ++kept;

    GtkWidget* toplevel = gtk_widget_get_toplevel(parent);
    GtkWidget* focus = GTK_IS_WINDOW(toplevel) ? gtk_window_get_focus(GTK_WINDOW(toplevel)) : nullptr;
    bool refocus = false;
    for (size_t i = kept; i < backToFront.size(); ++i) {
        GtkWidget* widget = backToFront[i];
        refocus = refocus || (focus && (focus == widget || gtk_widget_is_ancestor(focus, widget)));
        int left = 0;
        int top = 0;
        gtk_container_child_get(layout, widget, "x", &left, "y", &top, nullptr);
        g_object_ref(widget);
        gtk_container_remove(layout, widget);
        gtk_layout_put(GTK_LAYOUT(layout), widget, left, top);
        g_object_unref(widget);
    }
    if (!refocus) return;
    if (GTK_IS_ENTRY(focus)) gtk_entry_grab_focus_without_selecting(GTK_ENTRY(focus));
    else gtk_widget_grab_focus(focus);
}

void watchNativeSize(void* handle, std::function<void()> resized) {
    auto* data = new std::function<void()>(std::move(resized));
    g_signal_connect_data(placedWidget(handle), "size-allocate", G_CALLBACK(+[](GtkWidget*, GdkRectangle*, gpointer data) {
        std::function<void()> handler = *static_cast<std::function<void()>*>(data);
        handler();
    }), data, [](gpointer data, GClosure*) { delete static_cast<std::function<void()>*>(data); }, G_CONNECT_AFTER);
}

static bool paneSize(GtkWidget* widget, int& width, int& height) {
    GtkWidget* parent = gtk_widget_get_parent(widget);
    if (!GTK_IS_PANED(parent)) return false;
    GtkPaned* paned = GTK_PANED(parent);
    getNativeSize(parent, width, height);
    bool vertical = gtk_orientable_get_orientation(GTK_ORIENTABLE(paned)) == GTK_ORIENTATION_VERTICAL;
    int& along = vertical ? height : width;
    GtkWidget* first = gtk_paned_get_child1(paned);
    GtkWidget* second = gtk_paned_get_child2(paned);
    if (!first || !second) return true;
    int handle = 0;
    gtk_widget_style_get(parent, "handle-size", &handle, nullptr);
    gboolean positioned = FALSE;
    g_object_get(paned, "position-set", &positioned, nullptr);
    int available = std::max(0, along - handle);
    int requested[2][2] = {};
    gtk_widget_get_size_request(first, &requested[0][0], &requested[0][1]);
    gtk_widget_get_size_request(second, &requested[1][0], &requested[1][1]);
    int lowest = std::min(std::max(0, requested[0][vertical]), available);
    int highest = std::max(lowest, available - std::max(0, requested[1][vertical]));
    int position = std::clamp(positioned ? gtk_paned_get_position(paned) : available / 2, lowest, highest);
    along = widget == first ? position : available - position;
    return true;
}

// GTK's minimum size of the widget, its size request included. 
static void minimumSize(GtkWidget* widget, int& width, int& height) {
    bool hidden = !gtk_widget_get_visible(widget);
    if (hidden) {
        gtk_widget_set_child_visible(widget, FALSE);
        gtk_widget_show(widget);
    }
    GtkRequisition minimum = {};
    gtk_widget_get_preferred_size(widget, &minimum, nullptr);
    if (hidden) {
        gtk_widget_hide(widget);
        gtk_widget_set_child_visible(widget, TRUE);
    }
    width = minimum.width;
    height = minimum.height;
}

void setNativeBounds(void* handle, int left, int top, int width, int height) {
    GtkWidget* widget = placedWidget(handle);
    GtkWidget* parent = gtk_widget_get_parent(widget);
    if (GTK_IS_LAYOUT(parent)) gtk_layout_move(GTK_LAYOUT(parent), widget, left, top);
    if (width > 0 && height > 0) gtk_widget_set_size_request(widget, width, height);
}

// The size GTK gave it while it's shown, and otherwise its minimum size, or a split view's pane's part of it
void getNativeSize(void* handle, int& width, int& height) {
    GtkWidget* widget = placedWidget(handle);
    if (gtk_widget_get_mapped(widget)) {
        width = gtk_widget_get_allocated_width(widget);
        height = gtk_widget_get_allocated_height(widget);
        return;
    }
    if (paneSize(widget, width, height)) return;
    minimumSize(widget, width, height);
}

bool decodeImage(const void* data, size_t size, CanvasImage& image) {
    GdkPixbufLoader* loader = gdk_pixbuf_loader_new();
    bool written = gdk_pixbuf_loader_write(loader, static_cast<const guchar*>(data), size, nullptr);
    bool closed = gdk_pixbuf_loader_close(loader, nullptr);
    GdkPixbuf* pixbuf = written && closed ? gdk_pixbuf_loader_get_pixbuf(loader) : nullptr;
    if (pixbuf) {
        image.width = gdk_pixbuf_get_width(pixbuf);
        image.height = gdk_pixbuf_get_height(pixbuf);
        image.pixels.assign((size_t)image.width * image.height * 4, 0);
        cairo_surface_t* surface = cairo_image_surface_create_for_data(image.pixels.data(), CAIRO_FORMAT_ARGB32, image.width, image.height, image.width * 4);
        cairo_t* cairo = cairo_create(surface);
        gdk_cairo_set_source_pixbuf(cairo, pixbuf, 0, 0);
        cairo_paint(cairo);
        cairo_destroy(cairo);
        cairo_surface_destroy(surface);
    }
    g_object_unref(loader);
    return pixbuf != nullptr;
}

// Ends the loop, including when a modal file dialog runs its own loop inside it. quit() ends only the
// innermost loop, so an idle callback ends each outer one in turn.
void quitMainLoop() {
    if (Gtk::Main::level() == 0) {
        return;
    }
    Gtk::Main::quit();
    if (Gtk::Main::level() > 1) {
        Glib::signal_idle().connect([]() -> bool {
            const guint level = Gtk::Main::level();
            if (level == 0) {
                return false;
            }
            Gtk::Main::quit();
            return level > 1;
        });
    }
}

void GuiModule::startPlatform() {
    if (gtkMain) {
        return;
    }

    static int argc = 1;
    static char appName[] = "luwow";
    static char* argvStorage[] = { appName, nullptr };
    char** argv = argvStorage;

    // gtk_init() exits the process when there is no display. Check first so
    // the host can report the failure.
    if (!gtk_init_check(&argc, &argv)) {
        throw std::runtime_error("Failed to initialize GTK. A display session is required");
    }
    gtkMain = new Gtk::Main(argc, argv);

    // Match the control style of GTK to other platforms
    static const char* const Compact = R"(
        button { padding: 2px 6px; min-height: 0; min-width: 0; }
        entry { padding: 2px 4px; min-height: 0; }
        combobox button.combo { padding: 2px 4px; min-height: 0; }
        checkbutton { padding: 0; min-height: 0; }
        checkbutton check { min-width: 13px; min-height: 13px; margin: 0 4px 0 0; padding: 0; }
        treeview.view { padding: 1px 2px; }
        frame > label { padding: 0 2px; }
    )";
    GtkCssProvider* compact = gtk_css_provider_new();
    gtk_css_provider_load_from_data(compact, Compact, -1, nullptr);
    gtk_style_context_add_provider_for_screen(gdk_screen_get_default(), GTK_STYLE_PROVIDER(compact),
        GTK_STYLE_PROVIDER_PRIORITY_APPLICATION - 1);
    g_object_unref(compact);
}

bool GuiModule::post(const std::shared_ptr<MainThreadCall>& call) {
    g_idle_add(runMainThreadCall, new std::shared_ptr<MainThreadCall>(call));
    return true;
}

void GuiModule::runEvents(int milliseconds) {
    bool timedOut = false;
    guint timeout = g_timeout_add((guint)milliseconds, [](gpointer flag) -> gboolean {
        *static_cast<bool*>(flag) = true;
        return G_SOURCE_REMOVE;
    }, &timedOut);
    g_main_context_iteration(nullptr, TRUE);
    while (g_main_context_iteration(nullptr, FALSE)) {}
    if (!timedOut) g_source_remove(timeout);
}

void GuiModule::runLoop() {
    Gtk::Main::run();
}

} // namespace Luwow::Gui

#if defined(__GNUC__)
#pragma GCC diagnostic pop
#endif
