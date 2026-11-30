#include "Canvas.h"
#include "Window.h"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace Luwow::Gui {

Canvas::Canvas(const CanvasDescriptor& descriptor, IControl* parent) {
    window = windowOf(parent);

    area = Gtk::manage(new Gtk::DrawingArea());
    area->add_events(Gdk::BUTTON_PRESS_MASK | Gdk::BUTTON_RELEASE_MASK | Gdk::POINTER_MOTION_MASK | Gdk::SCROLL_MASK | Gdk::TOUCH_MASK);
    if (descriptor.Width > 0 && descriptor.Height > 0) {
        area->set_size_request(descriptor.Width, descriptor.Height);
    }
    areaOf(parent)->put(*area, descriptor.Left, descriptor.Top);
    area->show();

    // Disconnected when the area is deleted with the canvas
    area->signal_button_press_event().connect(sigc::mem_fun(*this, &Canvas::onButton), false);
    area->signal_button_release_event().connect(sigc::mem_fun(*this, &Canvas::onButton), false);
    area->signal_scroll_event().connect(sigc::mem_fun(*this, &Canvas::onScroll), false);
    area->signal_motion_notify_event().connect(sigc::mem_fun(*this, &Canvas::onMotion), false);
    area->signal_touch_event().connect(sigc::mem_fun(*this, &Canvas::onTouch), false);
    area->signal_draw().connect(sigc::mem_fun(*this, &Canvas::onDraw), false);
    // Its font, which TextSize sets, changed
    area->signal_style_updated().connect(sigc::mem_fun(*this, &Canvas::redraw));
}

Canvas::~Canvas() {
    delete area;
}

void Canvas::setBounds(int left, int top, int width, int height) {
    moveWidget(*area, left, top);
    if (width > 0 && height > 0) {
        area->set_size_request(width, height);
    }
}

void Canvas::redraw() {
    stale = true;
    area->queue_draw();
}

void Canvas::drawShape(const CanvasShape& shape) {
    if (stale || !backing || area->get_allocated_width() != backingWidth || area->get_allocated_height() != backingHeight) {
        redraw();
        return;
    }
    Gdk::Rectangle bounds = paintShape(Cairo::Context::create(backing), shape);
    area->queue_draw_area(bounds.get_x(), bounds.get_y(), bounds.get_width(), bounds.get_height());
}

bool Canvas::onDraw(const Cairo::RefPtr<Cairo::Context>& cairo) {
    int width = area->get_allocated_width();
    int height = area->get_allocated_height();
    if (width <= 0 || height <= 0) return false;
    if (!backing || width != backingWidth || height != backingHeight) {
        backing = area->get_window()->create_similar_image_surface(Cairo::FORMAT_ARGB32, width, height, 0);
        backingWidth = width;
        backingHeight = height;
        stale = true;
    }
    if (stale) {
        auto context = Cairo::Context::create(backing);
        context->set_operator(Cairo::OPERATOR_CLEAR);
        context->paint();
        context->set_operator(Cairo::OPERATOR_OVER);
        if (shapes) {
            for (const CanvasShape& shape : *shapes) paintShape(context, shape);
        }
        stale = false;
    }
    cairo->set_source(backing, 0, 0);
    cairo->paint();
    return false;
}

// A 1 pixel wide outline is drawn on the pixels' centers, half a pixel in, so it covers them rather than two halves
Gdk::Rectangle Canvas::paintShape(const Cairo::RefPtr<Cairo::Context>& cairo, const CanvasShape& shape) {
    int left = std::min(shape.x1, shape.x2);
    int top = std::min(shape.y1, shape.y2);
    Gdk::Rectangle bounds(left, top, std::max(shape.x1, shape.x2) - left, std::max(shape.y1, shape.y2) - top);
    cairo->save();
    if (shape.clipped) {
        cairo->rectangle(shape.clipLeft, shape.clipTop, shape.clipRight - shape.clipLeft, shape.clipBottom - shape.clipTop);
        cairo->clip();
    }
    cairo->set_source_rgb(shape.red / 255.0, shape.green / 255.0, shape.blue / 255.0);
    if (shape.kind == CanvasShape::Kind::FilledRect) {
        cairo->rectangle(shape.x1, shape.y1, shape.x2 - shape.x1, shape.y2 - shape.y1);
        cairo->fill();
    } else if (shape.kind == CanvasShape::Kind::Rect) {
        cairo->set_line_width(1);
        cairo->rectangle(shape.x1 + 0.5, shape.y1 + 0.5, shape.x2 - shape.x1 - 1, shape.y2 - shape.y1 - 1);
        cairo->stroke();
    } else if (shape.kind == CanvasShape::Kind::Line) {
        cairo->set_line_width(shape.thickness);
        cairo->move_to(shape.x1 + 0.5, shape.y1 + 0.5);
        cairo->line_to(shape.x2 + 0.5, shape.y2 + 0.5);
        cairo->stroke();
        int reach = shape.thickness + 1;
        bounds = Gdk::Rectangle(left - reach, top - reach, bounds.get_width() + reach * 2, bounds.get_height() + reach * 2);
    } else if (shape.kind == CanvasShape::Kind::Image) {
        const CanvasImage& image = *shape.image;
        // Cairo only reads it
        auto surface = Cairo::ImageSurface::create(const_cast<unsigned char*>(image.pixels.data()), Cairo::FORMAT_ARGB32,
            image.width, image.height, image.width * 4);
        cairo->save();
        cairo->translate(shape.x1, shape.y1);
        cairo->scale((double)(shape.x2 - shape.x1) / image.width, (double)(shape.y2 - shape.y1) / image.height);
        cairo->set_source(surface, 0, 0);
        cairo->paint();
        cairo->restore();
    } else {
        cairo->move_to(shape.x1, shape.y1);
        Glib::RefPtr<Pango::Layout> layout = area->create_pango_layout(shape.text);
        if (shape.textSize > 0) {
            Pango::FontDescription font = layout->get_context()->get_font_description();
            font.set_absolute_size(shape.textSize * PANGO_SCALE);
            layout->set_font_description(font);
        }
        layout->show_in_cairo_context(cairo);
        Pango::Rectangle ink;
        Pango::Rectangle logical;
        layout->get_pixel_extents(ink, logical);
        int right = std::max(ink.get_x() + ink.get_width(), logical.get_x() + logical.get_width());
        int bottom = std::max(ink.get_y() + ink.get_height(), logical.get_y() + logical.get_height());
        bounds = Gdk::Rectangle(shape.x1 - 1, shape.y1 - 1, right + 2, bottom + 2);
    }
    cairo->restore();
    if (shape.clipped) {
        Gdk::Rectangle clip(shape.clipLeft, shape.clipTop, shape.clipRight - shape.clipLeft, shape.clipBottom - shape.clipTop);
        gdk_rectangle_intersect(bounds.gobj(), clip.gobj(), bounds.gobj());
    }
    return bounds;
}

namespace {

// At x and y, with its pressure and angle where the device reports them, such as a pen. GTK gives both from 0 to 1,
// the angle as a part of a turn.
PointerData pointerAt(PointerData::source source, GdkEvent* event, double x, double y) {
    PointerData pointer = { .src = source, .pos = { .x = (int)x, .y = (int)y } };
    double value = 0;
    if (gdk_event_get_axis(event, GDK_AXIS_PRESSURE, &value)) pointer.pressure = (float)std::clamp(value, 0.0, 1.0);
    if (gdk_event_get_axis(event, GDK_AXIS_ROTATION, &value)) pointer.angle = (int)std::lround(std::clamp(value, 0.0, 1.0) * 360) % 360;
    return pointer;
}

} // namespace

bool Canvas::onButton(GdkEventButton* event) {
    bool down = event->type == GDK_BUTTON_PRESS;
    if ((!down && event->type != GDK_BUTTON_RELEASE) || gdk_event_get_pointer_emulated((GdkEvent*)event)) return true;
    if (event->button != GDK_BUTTON_PRIMARY && event->button != GDK_BUTTON_SECONDARY) return false;
    PointerData::source button = event->button == GDK_BUTTON_PRIMARY ? PointerData::Button1 : PointerData::Button2;
    input(down ? PointerPhase::Down : PointerPhase::Up, pointerAt(button, (GdkEvent*)event, event->x, event->y));
    return true;
}

// Over the canvas, or anywhere while a press grabs the pointer, with the button held: Button2 only when it's the
// right one alone, and Button1 while none is
bool Canvas::onMotion(GdkEventMotion* event) {
    if (gdk_event_get_pointer_emulated((GdkEvent*)event)) return true;
    bool right = (event->state & GDK_BUTTON3_MASK) && !(event->state & GDK_BUTTON1_MASK);
    input(PointerPhase::Move, pointerAt(right ? PointerData::Button2 : PointerData::Button1, (GdkEvent*)event, event->x, event->y));
    return true;
}

bool Canvas::onScroll(GdkEventScroll* event) {
    switch (event->direction) {
        case GDK_SCROLL_UP: scrolled(0, 1); break;
        case GDK_SCROLL_DOWN: scrolled(0, -1); break;
        case GDK_SCROLL_LEFT: scrolled(-1, 0); break;
        case GDK_SCROLL_RIGHT: scrolled(1, 0); break;
        case GDK_SCROLL_SMOOTH:
            if (event->delta_x != 0 || event->delta_y != 0) {
                scrolled((event->delta_x > 0) - (event->delta_x < 0), (event->delta_y < 0) - (event->delta_y > 0));
            }
            break;
    }
    return true;
}

// A touch is Button1
bool Canvas::onTouch(GdkEventTouch* event) {
    PointerData pointer = pointerAt(PointerData::Button1, (GdkEvent*)event, event->x, event->y);
    if (event->type == GDK_TOUCH_BEGIN) {
        input(PointerPhase::Down, pointer);
    } else if (event->type == GDK_TOUCH_UPDATE) {
        input(PointerPhase::Move, pointer);
    } else if (event->type == GDK_TOUCH_END || event->type == GDK_TOUCH_CANCEL) {
        input(PointerPhase::Up, pointer);
    }
    return true;
}

} // namespace Luwow::Gui
