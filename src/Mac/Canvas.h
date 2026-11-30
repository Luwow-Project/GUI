#pragma once

#include "IGuiModule.h"

namespace Luwow::Gui {

class Window;

// A flipped view, which reports the inputs started on it.
class Canvas : public ICanvas {
public:
    Canvas(const CanvasDescriptor& descriptor, IControl* parent);
    ~Canvas() override;
    void* getNativeHandle() const override { return nativeView; }

    void setBounds(int left, int top, int width, int height) override;
    void redraw() override;
    void drawShape(const CanvasShape& shape) override;

    // From the view, at a point from its top left, and the wheel's direction
    void mouse(InputPhase phase, InputType type, int x, int y) { input(phase, type, x, y); }
    void wheel(int right, int up) { scrolled(right, up); }

private:
    Window* window = nullptr;
    void* nativeView = nullptr;
};

} // namespace Luwow::Gui
