#pragma once

#include "IGuiModule.h"

#include <gtkmm/drawingarea.h>

namespace Luwow::Gui {

class Window;

// A drawing area, which reports the inputs started on it
class Canvas : public ICanvas {
public:
    Canvas(const CanvasDescriptor& descriptor, IControl* parent);
    ~Canvas() override;
    void* getNativeHandle() const override { return area->gobj(); }

    void setBounds(int left, int top, int width, int height) override;
    void redraw() override;
    void drawShape(const CanvasShape& shape) override;

private:
    bool onDraw(const Cairo::RefPtr<Cairo::Context>& cairo);
    // Draws a shape, returning the part of the canvas it covers
    Gdk::Rectangle paintShape(const Cairo::RefPtr<Cairo::Context>& cairo, const CanvasShape& shape);
    bool onButton(GdkEventButton* event);
    bool onScroll(GdkEventScroll* event);
    bool onMotion(GdkEventMotion* event);
    bool onTouch(GdkEventTouch* event);

    Window* window = nullptr;
    Gtk::DrawingArea* area = nullptr;
    // The shapes drawn on a surface of its size, which a shape added is drawn on alone. All of them are drawn on it
    // again when it's drawn while it's stale, which it is once the shapes or the font change otherwise.
    Cairo::RefPtr<Cairo::Surface> backing;
    int backingWidth = 0;
    int backingHeight = 0;
    bool stale = true;
};

} // namespace Luwow::Gui
