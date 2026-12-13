#pragma once

#include <string>
#include <vector>

namespace Luwow::Gui {

class Control;
class Ribbon;
class RibbonTab;
class Window;

// What each kind of control keeps of its native control on macOS, its Cocoa objects held as void* so the files that
// aren't Objective-C++ can include this. The kind's class derives from it, and the Mac files define the kind's native
// methods.

struct NativeWindow {
    bool open = true;
    // Shown and not yet closed, one of the windows the run loop runs for
    bool shown = false;
    void* nativeWindow = nullptr;
    // The main menu its MenuBar shows while it's key, nullptr for the default one
    void* nativeMenu = nullptr;
    void* nativeDelegate = nullptr;
};

struct NativeButton {
    void* nativeButton = nullptr;
    void* nativeTarget = nullptr;
};

struct NativeCheckbox {
    void* nativeButton = nullptr;
    void* nativeTarget = nullptr;
};

struct NativeDropdown {
    void* nativePopUp = nullptr;
    void* nativeTarget = nullptr;
};

// An outline view in a scroll view, which shows a list as an outline whose items have none under them
struct NativeListView {
    void* nativeScroll = nullptr;
    void* nativeOutline = nullptr;
    void* nativeSource = nullptr;
    bool updating = false;
};

struct NativeTextBox {
    void* nativeField = nullptr;
    void* nativeDelegate = nullptr;
    bool updating = false;
};

struct NativeTextArea {
    void* nativeScroll = nullptr;
    void* nativeTextView = nullptr;
    void* nativeObserver = nullptr;
    bool updating = false;
};

struct NativeTextLabel {
    void* nativeLabel = nullptr;
};

// macOS's bar progress indicator, animated while it's indeterminate
struct NativeProgressBar {
    void* nativeView = nullptr;
};

// A Panel's or a RibbonGroup's native frame: a view their controls are subviews of, over a box drawing its border and
// title
class PanelFrame {
public:
    // In parent's view at the bounds, or for a split view's pane, for the split view to add
    void create(Control& parent, const std::string& title, int left, int top, int width, int height);
    void destroy();
    void* getView() const { return nativeView; }
    void setTitle(const std::string& title);
    void setBounds(int left, int top, int width, int height);
    // How far in from each of its edges the inside of its frame is, its title included at the top, in pixels
    void getContentInset(int& left, int& top, int& right, int& bottom) const;

    // One of a split view's panes, which the split view places
    bool inSplit = false;

private:
    void* nativeView = nullptr;
};

struct NativePanel {
    PanelFrame frame;
};

// A frame like a Panel's on a ribbon tab's page
struct NativeRibbonGroup {
    PanelFrame frame;
};

// macOS's tab view, its tabs' items in order as its tab view items
struct NativeRibbon {
    void* nativeView = nullptr;
    void* nativeDelegate = nullptr;
    // In order
    std::vector<RibbonTab*> tabs;
    // The 0-based tab set or picked last, which may be past its tabs while they're put in
    int wanted = 0;
    // The tab selectionChanged last ran for, -2 before it has
    int reported = -2;
    // While the ribbon itself selects a tab, which isn't the user picking one
    bool selecting = false;
};

// A tab view item with its page as its view, which the ribbon puts in its tab view
struct NativeRibbonTab {
    Ribbon* ribbon = nullptr;
    void* nativeItem = nullptr;
    void* nativePage = nullptr;
};

// macOS's split view, with its panels' views in order as its subviews
struct NativeSplitView {
    void* nativeView = nullptr;
    void* nativeDelegate = nullptr;
    // Set before there are two panels to place the divider between
    int position = 0;
    // While a move puts the divider back within the minimums
    bool placing = false;
};

struct NativeMenuBar {
    Window* window = nullptr;
    void* nativeMainMenu = nullptr;
};

// A menu of the menu bar: a submenu of items, shown through its item in the bar
struct NativeMenu {
    void* nativeSubmenu = nullptr;
    // The NSMenuItem the bar shows the menu with
    void* nativeTopItem = nullptr;
};

struct NativeMenuItem {
    void* nativeMenuItem = nullptr;
    void* nativeTarget = nullptr;
};

} // namespace Luwow::Gui
