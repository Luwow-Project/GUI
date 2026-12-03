#pragma once

#include "IGuiModule.h"
#include <unordered_map>

namespace Luwow::Gui {

class Window : public IWindow {
public:
    Window(const WindowDescriptor& descriptor);
    ~Window() override;
    void show() override;
    void close() override;
    bool isOpen() const override { return open; }
    void* getNativeHandle() const override { return nativeWindow; }
    void setTitle(const std::string& title) override;
    void setBounds(int left, int top, int width, int height) override;
    void getBounds(int& left, int& top, int& width, int& height) const override;
    void getContentSize(int& width, int& height) const override;

    void* getNativeContentView() const;

    // The window was moved or resized
    void boundsChanged() {
        if (onBoundsChanged) onBoundsChanged();
    }
    // The window is closing, by close() or the user
    void willClose();
    // The main menu its MenuBar shows while it's key, nullptr for the default one
    void setMenu(void* menu);
    void* getMenu() const { return nativeMenu; }

private:
    bool open = true;
    // Shown and not yet closed, one of the windows the run loop runs for
    bool shown = false;
    void* nativeWindow = nullptr;
    void* nativeMenu = nullptr;
    void* nativeDelegate = nullptr;
};

// The window of a control's parent, a window or a panel or split view in one, and the view its view is a subview of
Window* windowOf(IControl* parent);
void* contentViewOf(IControl* parent);
// Keeps a button, text field, pop-up button or progress indicator at least the size its content needs, as GTK keeps a
// widget at its minimum size
void fitView(void* view);
// Shows the key window's menu in the menu bar, or else the frontmost open window's that has a MenuBar, or else the
// default one
void showKeyWindowMenu();

// The main loop's count of shown windows. Closing the last one ends the loop, and a window that's never
// shown doesn't keep it running.
void windowShown();
void windowClosed();

} // namespace Luwow::Gui
