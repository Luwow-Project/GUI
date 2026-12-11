#pragma once

#include "ControlNodes/Window.h"

namespace Luwow::Gui {

class Window final : public ControlNode::Window {
public:
    void createNative(Control* parent, size_t position) override;
    void destroyNative() override;
    void* getNativeHandle() const override { return nativeWindow; }
    void setBounds(int left, int top, int width, int height) override;
    bool isOpen() const override { return open; }

    void* getNativeContentView() const;

    // The window was moved or resized
    using ControlNode::Window::boundsChanged;
    // The window is closing, by close() or the user
    void willClose();
    // The main menu its MenuBar shows while it's key, nullptr for the default one
    void setMenu(void* menu);
    void* getMenu() const { return nativeMenu; }

private:
    void show() override;
    void close() override;
    void setTitle(const std::string& title) override;
    void getBounds(int& left, int& top, int& width, int& height) const override;
    void getContentSize(int& width, int& height) const override;

    bool open = true;
    // Shown and not yet closed, one of the windows the run loop runs for
    bool shown = false;
    void* nativeWindow = nullptr;
    void* nativeMenu = nullptr;
    void* nativeDelegate = nullptr;
};

// The view a control's view is a subview of: its parent's, a window's content view or the view a container's native
// handle is
void* contentViewOf(Control& parent);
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
