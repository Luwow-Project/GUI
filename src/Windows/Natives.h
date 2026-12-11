#pragma once

#include <cstdint>
#include <string>
#include <unordered_map>
#include <vector>

// We don't need windows.h
struct HWND__;
struct HMENU__;
struct HDC__;

namespace Luwow::Gui {

class Control;
class Window;
class Ribbon;
class RibbonTab;

// What each kind of control keeps of its native control on Windows. The kind's class derives from it, and the Windows
// files define the kind's native methods.

struct NativeWindow {
    // What a control registered with its window is told of its native control's notifications by: a WM_COMMAND's
    // notification code, or a WM_NOTIFY's
    using Notified = void (*)(Control& control, unsigned code);

    // The id a child control is made with, which its notifications come with
    uint16_t registerControl(Control& control, Notified notified);
    void unregisterControl(uint16_t id);
    // Tells the control registered with id of its notification. It may take the control away.
    void notify(uint16_t id, unsigned code);

    struct Registered {
        Control* control;
        Notified notified;
    };
    std::unordered_map<uint16_t, Registered> controls;
    HWND__* hWnd = nullptr;
    uint16_t nextControlId = 1;
    // Shown and not yet destroyed, one of the windows the message loop runs for
    bool shown = false;
};

struct NativeButton {
    Window* window = nullptr;
    HWND__* hButton = nullptr;
    uint16_t id = 0;
};

struct NativeCheckbox {
    Window* window = nullptr;
    HWND__* hCheck = nullptr;
    uint16_t id = 0;
};

struct NativeDropdown {
    Window* window = nullptr;
    HWND__* hCombo = nullptr;
    uint16_t id = 0;
};

// A tree-view control, which shows a list as a tree without lines or buttons
struct NativeListView {
    Window* window = nullptr;
    HWND__* hTree = nullptr;
    uint16_t id = 0;
    // While its items or selection are set, whose selection changes aren't the user's
    bool updating = false;
};

struct NativeTextBox {
    Window* window = nullptr;
    HWND__* hEdit = nullptr;
    uint16_t id = 0;
    bool updating = false;
};

struct NativeTextArea {
    Window* window = nullptr;
    HWND__* hEdit = nullptr;
    uint16_t id = 0;
    bool updating = false;
};

struct NativeTextLabel {
    Window* window = nullptr;
    HWND__* hLabel = nullptr;
};

struct NativeProgressBar {
    Window* window = nullptr;
    HWND__* hBar = nullptr;
};

// A Panel's or a RibbonGroup's native frame: a child window of its own class, which their controls are children of,
// drawing a group box's frame and its title itself.
class PanelFrame {
public:
    // In parent's native window at the bounds, drawing title, its owner's, which it keeps pointing to
    void create(Control& parent, const std::string& title, int left, int top, int width, int height);
    void destroy();
    HWND__* getHWND() const { return hPanel; }
    // Its owner's title changed, so the strip it's in is drawn again
    void retitled();
    void setBounds(int left, int top, int width, int height);
    // How far in from each of its edges the inside of its frame is, its title included at the top, in pixels
    void getContentInset(int& left, int& top, int& right, int& bottom) const;

    // For its window procedure
    void paint(HDC__* dc) const;
    void resized(int width, int height);

    // One of a split view's panes, which the split view places
    bool inSplit = false;
    Window* window = nullptr;

private:
    // The height of its title's line, which its frame's top line is halfway down
    int titleHeight() const;

    HWND__* hPanel = nullptr;
    const std::string* title = nullptr;
    // Its client area's size when it was last resized
    struct {
        long cx = 0;
        long cy = 0;
    } size;
};

struct NativePanel {
    PanelFrame frame;
};

// A frame like a Panel's on a ribbon tab's page
struct NativeRibbonGroup {
    PanelFrame frame;
};

// A child window of its own class holding the common controls' tab control, with the tabs' pages over its display
// area, the selected one's shown.
struct NativeRibbon {
    Window* window = nullptr;
    HWND__* hRibbon = nullptr;
    HWND__* hTabs = nullptr;
    // In order
    std::vector<RibbonTab*> tabs;
    // The 0-based tab set or picked last, which may be past its tabs while they're put in
    int wanted = 0;
    // The tab selectionChanged last ran for, -2 before it has
    int reported = -2;
};

// A ribbon tab's page, a child window of its own class over the ribbon's tab control, which the ribbon places and shows.
struct NativeRibbonTab {
    Window* window = nullptr;
    Ribbon* ribbon = nullptr;
    HWND__* hPage = nullptr;
};

// A child window of its own class, which its panels are children of.
struct NativeSplitView {
    Window* window = nullptr;
    HWND__* hSplit = nullptr;
    // In order
    std::vector<HWND__*> panes;
    // 0 until it's set or dragged
    int position = 0;
    // Where on the divider the drag holds it, while the user drags it
    int grip = -1;
    // Where the divider was when positionChanged last ran, -1 before it's laid out between two panels
    int reported = -1;
};

struct NativeMenuBar {
    Window* window = nullptr;
    HMENU__* menu = nullptr;
};

// A menu of a menu bar, a popup of items
struct NativeMenu {
    HMENU__* popup = nullptr;
    // The bar it was put in, and the bar's window
    HMENU__* bar = nullptr;
    Window* window = nullptr;
};

struct NativeMenuItem {
    Window* window = nullptr;
    // The menu it was put in
    HMENU__* owner = nullptr;
    uint16_t id = 0;
};

} // namespace Luwow::Gui
