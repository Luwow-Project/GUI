#pragma once

#include "ILuauModule.h"
#include "Descriptors.h"
#include <cstddef>
#include <cstdint>
#include <functional>
#include <memory>
#include <optional>
#include <string>
#include <vector>

namespace Luwow::Engine {
class ILuauHost;
}

// Abstract interface for the GUI API consistent across platform implementations.
// Each interface is a Control's native control on the platform. Destroying one takes it off the screen,
// and a Control destroys its children's native controls before its own.
namespace Luwow::Gui {

// The topics other libraries request the gui library's services on, through the host
namespace Topics {
    // Replies with the native handle of the control at the top of message.state's stack, getNativeHandle's, as
    // "<Type> <address>" in message.data, the address in decimal and 0 while the control is detached or its
    // window is closed. Result is 1 for a control, and stays 0 for anything else.
    inline constexpr const char* NativeHandle = "gui-native-handle";
    // Runs a function on the main thread, where the native controls are used, and waits for it. message.data is
    // "<function> <context>", the decimal addresses of a void (*)(void*) and what it's called with. Result is 1
    // once it ran, and stays 0 when the main loop has ended.
    inline constexpr const char* RunOnMainThread = "gui-run-on-main-thread";
}

class IControl {
public:
    virtual ~IControl() = default;
    // The platform's object of the native control, for other libraries to build on.
    virtual void* getNativeHandle() const = 0;
};

// A control the user activates, such as a button or a menu item, which runs onCommand
class ICommandControl : public IControl {
public:
    std::function<void()> onCommand;
};

// A text field's events, which run on the main thread
class ITextEditorControl : public IControl {
public:
    virtual ~ITextEditorControl() = default;
    // The user changed the text
    std::function<void()> onTextChanged;
    // The text scrolled, by the user or as the text changed. Where the platform doesn't report it, it doesn't run:
    // a TextBox on Windows and macOS.
    std::function<void()> onScrolled;
};

class IWindow : public IControl {
public:
    virtual ~IWindow() = default;
    // Runs on the main thread when the window is moved or resized, by the user or by setBounds
    std::function<void()> onBoundsChanged;

    virtual void show() = 0;
    virtual void close() = 0;
    // Whether the window is still on screen, false once it's closed
    virtual bool isOpen() const = 0;
    virtual void setTitle(const std::string& title) = 0;
    virtual void setBounds(int left, int top, int width, int height) = 0;
    virtual void getBounds(int& left, int& top, int& width, int& height) const = 0;
    virtual void getContentSize(int& width, int& height) const = 0;
};

class IButton : public ICommandControl {
public:
    virtual ~IButton() = default;
    virtual void setCaption(const std::string& caption) = 0;
    virtual void setBounds(int left, int top, int width, int height) = 0;
};

class ITextLabel : public IControl {
public:
    virtual ~ITextLabel() = default;
    virtual void setText(const std::string& text) = 0;
    virtual void setBounds(int left, int top, int width, int height) = 0;
};

// A single-line text field.
class ITextBox : public ITextEditorControl {
public:
    virtual ~ITextBox() = default;
    std::function<void(bool enter)> onCommitted;
    // For the platform. The handler may remove the text box, so it's called from a copy and nothing of it is used after.
    void committed(bool enter) {
        std::function<void(bool)> handler = onCommitted;
        if (handler) handler(enter);
    }
    virtual void setText(const std::string& text) = 0;
    virtual std::string getText() const = 0;
    virtual void setBounds(int left, int top, int width, int height) = 0;
};

// A multi-line text field
class ITextArea : public ITextEditorControl {
public:
    virtual ~ITextArea() = default;
    virtual void setText(const std::string& text) = 0;
    virtual std::string getText() const = 0;
    virtual void setBounds(int left, int top, int width, int height) = 0;
};

// A list of items the user picks one of. Index is 0-based, -1 for no item.
class IDropdown : public IControl {
public:
    virtual ~IDropdown() = default;
    std::function<void()> onSelectionChanged;
    virtual void setItems(const std::vector<std::string>& items) = 0;
    virtual void setSelected(int index) = 0;
    virtual int getSelected() const = 0;
    virtual void setBounds(int left, int top, int width, int height) = 0;
};

// A check box, which the user toggles by activating it
class ICheckbox : public ICommandControl {
public:
    virtual ~ICheckbox() = default;
    virtual void setCaption(const std::string& caption) = 0;
    virtual void setChecked(bool checked) = 0;
    virtual bool isChecked() const = 0;
    virtual void setBounds(int left, int top, int width, int height) = 0;
};

// A native frame with its title, which holds controls placed from its top left.
class IProgressBar : public IControl {
public:
    virtual ~IProgressBar() = default;
    // From 0 to 1
    virtual void setValue(double value) = 0;
    virtual void setIndeterminate(bool indeterminate) = 0;
    virtual void setBounds(int left, int top, int width, int height) = 0;
};

// One of a ribbon's tabs, with the page its groups are put on, made with the ribbon as its parent
class IRibbonTab : public IControl {
public:
    virtual ~IRibbonTab() = default;
    virtual void setTitle(const std::string& title) = 0;
};

// A strip of tabs, showing the page of the one selected.
class IRibbon : public IControl {
public:
    virtual ~IRibbon() = default;
    std::function<void()> onSelectionChanged;
    std::function<void()> onResized;
    virtual void setBounds(int left, int top, int width, int height) = 0;
    // A tab made with the ribbon as its parent, at the 0-based index among its tabs
    virtual void insertTab(size_t index, IRibbonTab* tab) = 0;
    // A tab whose native control is gone, which is only compared
    virtual void removeTab(IRibbonTab* tab) = 0;
    // 0-based, kept within its tabs
    virtual void setSelected(int index) = 0;
    // 0-based, -1 while it has no tabs
    virtual int getSelected() const = 0;
    // The size of the area a page has below the tabs
    virtual void getPageSize(int& width, int& height) const = 0;
};

class IPanel : public IControl {
public:
    virtual ~IPanel() = default;
    virtual void setTitle(const std::string& title) = 0;
    virtual void setBounds(int left, int top, int width, int height) = 0;
    // How far in from each of its edges the inside of its frame is, its title included at the top, in pixels
    virtual void getContentInset(int& left, int& top, int& right, int& bottom) const = 0;
};

// Two panels side by side, or one above the other when it's vertical, with a divider between them that the user drags,
// resizing both. The position is the first panel's width or height, which keeps it when the split view is resized.
class ISplitView : public IControl {
public:
    virtual ~ISplitView() = default;
    std::function<void()> onPositionChanged;
    virtual void setVertical(bool vertical) = 0;
    // 0 for the platform's
    virtual void setPosition(int position) = 0;
    // The least length along it each panel is given, so the divider can't be dragged or set past them. The first's
    // wins when there isn't room for both.
    virtual void setMinimums(int first, int second) = 0;
    virtual int getPosition() const = 0;
    virtual void setBounds(int left, int top, int width, int height) = 0;
    // A panel made with the split view as its parent, at the index among its panels
    virtual void insertPane(size_t index, IPanel* pane) = 0;
    // A panel whose native control is gone, which is only compared
    virtual void removePane(IPanel* pane) = 0;
};

// A list of items the user picks one of, a tree when an item has items under it.
class IListView : public IControl {
public:
    virtual ~IListView() = default;
    std::function<void()> onSelectionChanged;
    virtual void setItems(const std::vector<ListItem>& items) = 0;
    virtual void setSelected(const std::vector<int>& path) = 0;
    virtual std::vector<int> getSelected() const = 0;
    virtual void setBounds(int left, int top, int width, int height) = 0;
};

struct PointerData {
    enum source {
        Button1,
        Button2,
        Button3
    } src;

    struct position {
        int x;
        int y;
    } pos;

    // From 0 to 1, and from 0 to 359 degrees. Empty from a device that doesn't report it, such as a mouse.
    std::optional<float> pressure;
    std::optional<int> angle;
};

// Where an input is in its life on a canvas
enum class PointerPhase {
    Down,
    Move,
    Up
};

// A picture decoded for a canvas
struct CanvasImage {
    int width = 0;
    int height = 0;
    std::vector<unsigned char> pixels;
};

// Decodes the image file's data
bool decodeImage(const void* data, size_t size, CanvasImage& image);

// A shape drawn on a canvas, in pixels from its top left.
struct CanvasShape {
    enum class Kind { Line, Rect, FilledRect, Text, Image };
    Kind kind = Kind::Line;
    int x1 = 0;
    int y1 = 0;
    int x2 = 0;
    int y2 = 0;
    // 0 to 255
    unsigned char red = 0;
    unsigned char green = 0;
    unsigned char blue = 0;
    // In pixels, a line's and a rectangle's outline's
    int thickness = 1;
    std::string text;
    // The text's height in pixels, 0 for the canvas's TextSize
    int textSize = 0;
    std::shared_ptr<const CanvasImage> image;
    // Only what's within the clip rectangle, its left and top in and its right and bottom out, is drawn
    bool clipped = false;
    int clipLeft = 0;
    int clipTop = 0;
    int clipRight = 0;
    int clipBottom = 0;
};

// A surface drawn on, with its shapes or by other libraries through its native handle.
class ICanvas : public IControl {
public:
    virtual ~ICanvas() = default;
    std::function<void(PointerPhase phase, PointerData pointerData)> onInput;
    // What it draws, in order, which its control holds. nullptr for nothing.
    const std::vector<CanvasShape>* shapes = nullptr;
    virtual void setBounds(int left, int top, int width, int height) = 0;
    virtual void redraw() = 0;
    virtual void drawShape(const CanvasShape& shape) = 0;

protected:
    // The handler may remove the canvas, so it's called from a copy and nothing of the canvas is used after
    void input(PointerPhase phase, PointerData pointerData) {
        std::function<void(PointerPhase, PointerData)> handler = onInput;
        if (handler) handler(phase, pointerData);
    }
    // A turn of the scroll wheel, which begins and ends at once. Each way is 1, -1 or 0 as onInput gives it.
    void scrolled(int right, int up) {
        std::function<void(PointerPhase, PointerData)> handler = onInput;
        if (!handler) return;
        PointerData data { .src = PointerData::source::Button3, .pos = PointerData::position { .x = right, .y = up } };
        handler(PointerPhase::Down, data);
        handler(PointerPhase::Up, data);
    }
};

class IMenuItem : public ICommandControl {
public:
    virtual ~IMenuItem() = default;
    virtual void setTitle(const std::string& title) = 0;
};

class IMenu : public IControl {
public:
    virtual ~IMenu() = default;
    virtual void setTitle(const std::string& title) = 0;
    virtual void insertItem(size_t index, IMenuItem* item) = 0;
};

class IMenuBar : public IControl {
public:
    virtual ~IMenuBar() = default;
    virtual void insertMenu(size_t index, IMenu* menu) = 0;
};

// Interface for the GUI API consistent across platforms
class IGuiModule : public Luwow::Engine::ILuauModule {
public:
    virtual ~IGuiModule() = default;
    virtual Luwow::Engine::ILuauHost* getHost() const = 0;
    virtual bool isMainThread() const = 0;
    // Runs work on the main thread and waits for it, releasing the state lock meanwhile. Returns false,
    // without running it, when the main thread's message loop has ended or won't run.
    virtual bool runOnMainThread(const std::function<void()>& work) = 0;

    virtual IWindow* createWindow(const WindowDescriptor& descriptor) = 0;
    virtual IPanel* createPanel(const PanelDescriptor& descriptor, IControl* parent) = 0;
    virtual ISplitView* createSplitView(const SplitViewDescriptor& descriptor, IControl* parent) = 0;
    virtual IProgressBar* createProgressBar(const ProgressBarDescriptor& descriptor, IControl* parent) = 0;
    virtual IRibbon* createRibbon(const RibbonDescriptor& descriptor, IControl* parent) = 0;
    virtual IRibbonTab* createRibbonTab(const RibbonTabDescriptor& descriptor, IControl* parent) = 0;
    virtual IButton* createButton(const ButtonDescriptor& descriptor, IControl* parent) = 0;
    virtual ITextLabel* createTextLabel(const TextLabelDescriptor& descriptor, IControl* parent) = 0;
    virtual ITextBox* createTextBox(const TextBoxDescriptor& descriptor, IControl* parent) = 0;
    virtual ITextArea* createTextArea(const TextAreaDescriptor& descriptor, IControl* parent) = 0;
    virtual IDropdown* createDropdown(const DropdownDescriptor& descriptor, IControl* parent) = 0;
    virtual ICheckbox* createCheckbox(const CheckboxDescriptor& descriptor, IControl* parent) = 0;
    virtual IListView* createListView(const ListViewDescriptor& descriptor, IControl* parent) = 0;
    virtual ICanvas* createCanvas(const CanvasDescriptor& descriptor, IControl* parent) = 0;
    virtual IMenuBar* createMenuBar(IWindow* window) = 0;
    virtual IMenu* createMenu(const MenuDescriptor& descriptor) = 0;
    virtual IMenuItem* createMenuItem(const MenuItemDescriptor& descriptor, IWindow* window) = 0;
    virtual std::vector<std::string> showFileDialog(const FileDialogDescriptor& descriptor, IWindow* parent) = 0;
};

} // namespace Luwow::Gui
