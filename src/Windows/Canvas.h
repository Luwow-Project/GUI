#pragma once

#include "IGuiModule.h"
#include <windows.h>
#include <climits>

namespace Luwow::Gui {

class Window;

// A child window of its own class
class Canvas : public ICanvas {
public:
    Canvas(const CanvasDescriptor& descriptor, IControl* parent);
    ~Canvas();
    void* getNativeHandle() const override { return hCanvas; }

    void setBounds(int left, int top, int width, int height) override;
    void redraw() override;
    void drawShape(const CanvasShape& shape) override;

private:
    // Draws the shapes, or one, returning the part of the canvas it covers
    void paint(HDC dc) const;
    RECT paintShape(HDC dc, const CanvasShape& shape) const;
    // Paints a part of the canvas again from its bitmap, all of it for NULL
    void show(const RECT* area);
    void updateBacking();
    void releaseBacking();
    static LRESULT CALLBACK Proc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);
    // A mouse button pressed or released on the canvas, at a point of its client area
    void press(PointerData::source button, POINT point);
    void release(PointerData::source button, POINT point);
    // The mouse moved over the canvas, or anywhere while a press holds the capture
    void moved(POINT point);
    // The capture was taken away, which ends the presses left where the cursor is
    void captureLost();

    Window* window = nullptr;
    HWND hCanvas = nullptr;
    bool pressed[2] = {};
    // Where the mouse last moved to
    POINT lastMove = { INT_MIN, INT_MIN };
    // Its text's, the default GUI font's while it's NULL
    HFONT font = NULL;
    // The shapes drawn on a bitmap of its size, which a shape added is drawn on alone.
    HDC backing = NULL;
    HBITMAP backingBitmap = NULL;
    HGDIOBJ backingPrevious = NULL;
    int backingWidth = 0;
    int backingHeight = 0;
    bool stale = true;
};

} // namespace Luwow::Gui
