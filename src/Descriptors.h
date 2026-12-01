#pragma once

#include <string>
#include <vector>

struct lua_State;

namespace Luwow::Gui {

enum class FileDialogMode {
    OpenFile,
    OpenFiles,
    OpenFolder,
    SaveFile,
};

struct FileDialogFilter {
    std::string Name;
    std::vector<std::string> Extensions;
};

struct FileDialogDescriptor {
    std::string Type = "";
    FileDialogMode Mode = FileDialogMode::OpenFile;
    std::string Title = "";
    std::string InitialDirectory = "";
    std::string DefaultFileName = "";
    std::vector<FileDialogFilter> Filters;
};

struct WindowDescriptor {
    std::string Title = "";
    int Width = 0;
    int Height = 0;
    int Left = 0;
    int Top = 0;
    // The size of the area its controls are placed in, which the window gives
    int ContentWidth = 0;
    int ContentHeight = 0;
};

// What every control in a window has: its bounds in the window, and whether it's shown and can be used
struct DefaultDescriptor {
    int Width = 0;
    int Height = 0;
    int Left = 0;
    int Top = 0;
    bool Visible = true;
    bool Enabled = true;
    // The height of its text in pixels, 0 for the platform's. Only a control with text has it.
    int TextSize = 0;
};

// A frame with its title, holding controls
struct PanelDescriptor : DefaultDescriptor {
    std::string Title = "";
};

// Two panels side by side, or one above the other, with a divider between them
struct SplitViewDescriptor : DefaultDescriptor {
    bool Vertical = false;
    // The first panel's width, or height when they're one above the other, in pixels. 0 for the platform's.
    int DividerPosition = 0;
    // The least width, or height when they're one above the other, each panel is given, which keeps the divider
    // within them. 0 for none.
    int MinimumFirst = 0;
    int MinimumSecond = 0;
};

// A bar showing how much of some work is done
struct ProgressBarDescriptor : DefaultDescriptor {
    // From 0, none of it, to 1, all of it
    double Value = 0;
    // The work's length isn't known, so the bar moves on its own rather than showing Value
    bool Indeterminate = false;
};

// Tabs above a page each, each page holding groups of controls side by side
struct RibbonDescriptor : DefaultDescriptor {
    // The 1-based position of the tab shown, 0 while it has none
    int SelectedTab = 1;
};

// One of a ribbon's tabs and its page
struct RibbonTabDescriptor {
    std::string Title;
};

// A titled group of controls on a ribbon's page, which the ribbon places and sizes
struct RibbonGroupDescriptor {
    std::string Title;
    // How many controls are stacked in a column
    int Rows = 1;
};

struct ButtonDescriptor : DefaultDescriptor {
    std::string Caption = "";
};

struct TextLabelDescriptor : DefaultDescriptor {
    std::string Text = "";
};

struct TextBoxDescriptor : DefaultDescriptor {
    std::string Text = "";
};

struct TextAreaDescriptor : DefaultDescriptor {
    std::string Text = "";
};

struct DropdownDescriptor : DefaultDescriptor {
    std::vector<std::string> Items;
    // 1-based, 0 for no item
    int SelectedIndex = 0;
};

struct CheckboxDescriptor : DefaultDescriptor {
    std::string Caption = "";
    bool Checked = false;
};

// An item of a list, a tree's with its own items under it
struct ListItem {
    std::string Text;
    std::vector<ListItem> Children;

    bool operator==(const ListItem& other) const = default;
};

// A list of items the user picks one of, a tree when an item has items under it
struct ListViewDescriptor : DefaultDescriptor {
    std::vector<ListItem> Items;
    // The 1-based position of the item selected at each level, empty for none
    std::vector<int> SelectedIndex;
};

// A surface other libraries draw on, which reports the inputs started on it
struct CanvasDescriptor : DefaultDescriptor {};

struct MenuBarDescriptor {};

struct MenuDescriptor {
    std::string Title = "";
};

struct MenuItemDescriptor {
    std::string Title = "";
};

// The two numbers of the {x, y} or {width, height} table at index, false if it isn't one
bool readPair(lua_State* L, int index, int& first, int& second);
// Pushes a new {first, second} table
void pushPair(lua_State* L, int first, int second);

// The file dialog descriptor, the table at index
FileDialogDescriptor getFileDialogDescriptor(lua_State* L, int index);

} // namespace Luwow::Gui
