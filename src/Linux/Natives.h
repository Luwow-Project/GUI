#pragma once

#include <sigc++/connection.h>
#include <string>
#include <vector>

// gtkmm's widgets, declared so what includes this doesn't need gtkmm
namespace Gtk {
    class Box;
    class Button;
    class CheckButton;
    class ComboBoxText;
    class Entry;
    class Frame;
    class Label;
    class Layout;
    class Menu;
    class MenuBar;
    class MenuItem;
    class Notebook;
    class Paned;
    class ProgressBar;
    class ScrolledWindow;
    class TextView;
    class TreeStore;
    class TreeView;
    class Widget;
    class Window;
} // namespace Gtk

namespace Luwow::Gui {

class Control;
class Ribbon;
class RibbonTab;

// What each kind of control keeps of its native control on Linux. The kind's class derives from it, and the Linux files
// define the kind's native methods.

struct NativeWindow {
    // Its own, deleted with its native control
    Gtk::Window* gtkWindow = nullptr;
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

struct NativeButton {
    Gtk::Button* button = nullptr;
    sigc::connection clicked;
};

struct NativeCheckbox {
    Gtk::CheckButton* check = nullptr;
    sigc::connection toggledConnection;
    bool updating = false;
};

struct NativeDropdown {
    Gtk::ComboBoxText* combo = nullptr;
    sigc::connection changed;
    bool updating = false;
};

// A tree view in a scrolled window, which shows a list as a tree without expanders
struct NativeListView {
    // The tree view's model, which it holds
    Gtk::TreeStore* store = nullptr;
    Gtk::TreeView* treeView = nullptr;
    Gtk::ScrolledWindow* scrolled = nullptr;
    sigc::connection changed;
    bool updating = false;
};

struct NativeTextBox {
    Gtk::Entry* entry = nullptr;
    sigc::connection changed;
    sigc::connection activated;
    sigc::connection focusLeft;
    bool updating = false;
};

struct NativeTextArea {
    Gtk::ScrolledWindow* scrolled = nullptr;
    Gtk::TextView* textView = nullptr;
    sigc::connection changed;
    bool updating = false;
};

struct NativeTextLabel {
    Gtk::Label* label = nullptr;
};

struct NativeProgressBar {
    Gtk::ProgressBar* bar = nullptr;
    sigc::connection pulsing;
};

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

struct NativePanel {
    PanelFrame frame;
};

// A frame like a Panel's on a ribbon tab's page
struct NativeRibbonGroup {
    PanelFrame frame;
};

// GTK's notebook, its tabs' pages in order as its pages
struct NativeRibbon {
    Gtk::Notebook* notebook = nullptr;
    // In order
    std::vector<RibbonTab*> tabs;
    sigc::connection switched;
    sigc::connection resizedConnection;
    // The 0-based tab set or picked last, which may be past its tabs while they're put in
    int wanted = 0;
    // The tab selectionChanged last ran for, -2 before it has
    int reported = -2;
    // The page size it last laid out for
    int pageWidth = -1;
    int pageHeight = -1;
};

// A ribbon tab's page, a layout its groups are put in, which the ribbon puts in its notebook
struct NativeRibbonTab {
    Ribbon* ribbon = nullptr;
    Gtk::Layout* page = nullptr;
};

// GTK's paned, with its panels in order as its first and second child
struct NativeSplitView {
    Gtk::Paned* paned = nullptr;
    // In order
    std::vector<Gtk::Widget*> panes;
    sigc::connection moved;
};

struct NativeMenuBar {
    Gtk::MenuBar* menuBar = nullptr;
};

// A menu of a menu bar: the title in the bar, and the popup of items it opens
struct NativeMenu {
    Gtk::MenuItem* titleItem = nullptr;
    Gtk::Menu* popup = nullptr;
};

struct NativeMenuItem {
    Gtk::MenuItem* item = nullptr;
    sigc::connection activate;
};

} // namespace Luwow::Gui
