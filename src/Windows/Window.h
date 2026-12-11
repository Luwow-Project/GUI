#pragma once

#include "ControlNodes/Window.h"
#include <cstdint>
#include <unordered_map>
#include <windows.h>

namespace Luwow::Gui {

class Window final : public ControlNode::Window {
public:
    // What a control registered with its window is told of its native control's notifications by: a WM_COMMAND's
    // notification code, or a WM_NOTIFY's
    using Notified = void (*)(Control& control, UINT code);

    void createNative(Control* parent, size_t position) override;
    void destroyNative() override;
    void* getNativeHandle() const override { return hWnd; }
    void setBounds(int left, int top, int width, int height) override;
    bool isOpen() const override { return hWnd != NULL; }
    HWND getHWND() const { return hWnd; }

    // The id a child control is made with, which its notifications come with
    uint16_t registerControl(Control& control, Notified notified);
    void unregisterControl(uint16_t id);
    // Tells the control registered with id of its notification. It may take the control away.
    void notify(uint16_t id, UINT code);

    // The window was destroyed, by close() or the user, along with its child controls and menu bar
    void destroyed();
    // The window was moved or resized
    using ControlNode::Window::boundsChanged;

private:
    void show() override;
    void close() override;
    void setTitle(const std::string& title) override;
    void getBounds(int& left, int& top, int& width, int& height) const override;
    void getContentSize(int& width, int& height) const override;

    struct Registered {
        Control* control;
        Notified notified;
    };
    std::unordered_map<uint16_t, Registered> controls;
    HWND hWnd = NULL;
    uint16_t nextControlId = 1;
    // Shown and not yet destroyed, one of the windows the message loop runs for
    bool shown = false;
};

// The window a control is made in, which is open: its parent's
Window* windowOf(Control& parent);
// The native window a control is made in: its parent's
HWND hostOf(Control& parent);

// The system's message font with text the size in pixels high, made once for each size and kept. NULL for 0, the
// system font controls have by default.
HFONT messageFont(int size);
// Draws what's behind a part of a control again, from its client area's top left, for a control that draws no
// background to draw over
void redrawBehind(HWND control, RECT area);

// The main loop's count of shown windows. Closing the last one ends the loop, and a window that's never
// shown doesn't keep it running.
void windowShown();
void windowClosed();

} // namespace Luwow::Gui
