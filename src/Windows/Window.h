#pragma once

#include "IGuiModule.h"
#include <vector>
#include <windows.h>
#include <unordered_map>

namespace Luwow::Gui {

class Window : public IWindow {
public:
    Window(const WindowDescriptor& descriptor);
    ~Window();
    virtual void show() override;
    virtual void close() override;
    bool isOpen() const override { return hWnd != NULL; }
    void* getNativeHandle() const override { return hWnd; }
    void setTitle(const std::string& title) override;
    void setBounds(int left, int top, int width, int height) override;
    void getBounds(int& left, int& top, int& width, int& height) const override;
    void getContentSize(int& width, int& height) const override;
    uint16_t registerControl(IControl* control);
    void unregisterControl(uint16_t id);
    IControl* getControl(uint16_t id) const;

    // The window was destroyed, by close() or the user, along with its child controls and menu bar
    void destroyed();
    // The window was moved or resized
    void boundsChanged() {
        if (onBoundsChanged) onBoundsChanged();
    }

    HWND getHWND() const { return hWnd; };

private:
    uint16_t nextControlId = 1;
    std::unordered_map<uint16_t, IControl*> controls;
    HWND hWnd;
    // Shown and not yet destroyed, one of the windows the message loop runs for
    bool shown = false;
};

// The window of a control's parent
Window* windowOf(IControl* parent);
HWND hostOf(IControl* parent);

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
