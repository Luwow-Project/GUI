#pragma once

#include "Control.h"
#include "Property.h"

#include <array>
#include <optional>

namespace Luwow::Gui::ControlNode {

// A surface in a window, drawn on with its methods or by other libraries through its native handle.
class Canvas : public Control {
public:
    static constexpr const char* TypeName = "Canvas";
    static const std::vector<Property<Canvas>>& GetProperties();

    template <typename H>
    static std::vector<typename H::MethodDef> Methods() {
        return {
            { "drawLine", &H::template invoke<&Canvas::drawLine> },
            { "drawRect", &H::template invoke<&Canvas::drawRect> },
            { "drawText", &H::template invoke<&Canvas::drawText> },
            { "drawImage", &H::template invoke<&Canvas::drawImage> },
            { "setClip", &H::template invoke<&Canvas::setClip> },
            { "clear", &H::template invoke<&Canvas::clear> },
        };
    }

    using Control::Control;
    const char* typeName() const override { return TypeName; }
    void pushHandle(lua_State* L) override;
    std::vector<const char*> events() const override { return { "PointerDown", "PointerMove", "PointerUp" }; }
    const DefaultDescriptor* defaultDescriptor() const override { return &properties; }
    void readProperties(lua_State* L, int index) override;
    void createNative(lua_State* L, Control* parent, size_t position) override;
    void destroyNative() override { native.reset(); }

    CanvasDescriptor properties;
    std::unique_ptr<ICanvas> native;
    // What's drawn, in order, kept while it's detached for the native control it gets
    std::vector<CanvasShape> shapes;

private:
    // canvas:drawLine(from, to, color?, thickness?)
    static int drawLine(lua_State* L, Canvas& canvas);
    // canvas:drawRect(position, size, color?, filled?)
    static int drawRect(lua_State* L, Canvas& canvas);
    // canvas:drawText(text, position, color?, size?)
    static int drawText(lua_State* L, Canvas& canvas);
    // canvas:drawImage(data, position, size?), the image file in a buffer, at its own size by default
    static int drawImage(lua_State* L, Canvas& canvas);
    // canvas:setClip(position, size), cutting what's drawn after it off outside that rectangle, or canvas:setClip() for none
    static int setClip(lua_State* L, Canvas& canvas);
    // canvas:clear(), taking away everything drawn, and the clip rectangle
    static int clear(lua_State* L, Canvas& canvas);
    // Left, top, right and bottom of the clip rectangle shapes drawn now get
    std::optional<std::array<int, 4>> clip;
    void add(CanvasShape shape);
};

} // namespace Luwow::Gui::ControlNode
