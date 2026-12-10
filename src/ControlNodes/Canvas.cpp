#include "Canvas.h"
#include "Handle.h"
#include "Window.h"

namespace Luwow::Gui::ControlNode {

namespace {

const char* sourceName(PointerData::source source) {
    switch (source) {
        case PointerData::Button1: return "Button1";
        case PointerData::Button2: return "Button2";
        case PointerData::Button3: return "Button3";
    }
    return "";
}

const char* phaseEvent(PointerPhase phase) {
    switch (phase) {
        case PointerPhase::Down: return "PointerDown";
        case PointerPhase::Move: return "PointerMove";
        case PointerPhase::Up: return "PointerUp";
    }
    return "";
}

// { source, position = { x, y }, pressure, angle }, without pressure and angle when the device doesn't report them
void pushPointer(lua_State* L, const PointerData& pointer) {
    lua_createtable(L, 0, 4);
    lua_pushstring(L, sourceName(pointer.src));
    lua_setfield(L, -2, "source");
    lua_createtable(L, 0, 2);
    lua_pushinteger(L, pointer.pos.x);
    lua_setfield(L, -2, "x");
    lua_pushinteger(L, pointer.pos.y);
    lua_setfield(L, -2, "y");
    lua_setfield(L, -2, "position");
    if (pointer.pressure) {
        lua_pushnumber(L, *pointer.pressure);
        lua_setfield(L, -2, "pressure");
    }
    if (pointer.angle) {
        lua_pushinteger(L, *pointer.angle);
        lua_setfield(L, -2, "angle");
    }
}

// The {x, y} or {width, height} argument
void pointArg(lua_State* L, int index, int& first, int& second) {
    if (!readPair(L, index, first, second)) luaL_typeerror(L, index, "a table of two numbers");
}

// The optional { red, green, blue } argument, each 0 to 255, black when it's left out
void colorArg(lua_State* L, int index, CanvasShape& shape) {
    if (lua_isnoneornil(L, index)) return;
    bool read = lua_istable(L, index) && lua_objlen(L, index) == 3;
    unsigned char* channels[] = { &shape.red, &shape.green, &shape.blue };
    for (int i = 0; read && i < 3; ++i) {
        lua_rawgeti(L, index, i + 1);
        double value = lua_isnumber(L, -1) ? lua_tonumber(L, -1) : -1;
        lua_pop(L, 1);
        read = value >= 0 && value <= 255;
        if (read) *channels[i] = (unsigned char)value;
    }
    if (!read) luaL_argerror(L, index, "a color must be { red, green, blue }, each 0 to 255");
}

} // namespace

const std::vector<Property<Canvas>>& Canvas::GetProperties() {
    static const std::vector<Property<Canvas>> properties = withDefaultTextProperties<Canvas>({});
    return properties;
}

void Canvas::add(CanvasShape shape) {
    if (clip) {
        shape.clipped = true;
        shape.clipLeft = (*clip)[0];
        shape.clipTop = (*clip)[1];
        shape.clipRight = (*clip)[2];
        shape.clipBottom = (*clip)[3];
    }
    shapes.push_back(std::move(shape));
    if (native) native->drawShape(shapes.back());
}

int Canvas::drawLine(lua_State* L, Canvas& canvas) {
    CanvasShape shape;
    pointArg(L, 2, shape.x1, shape.y1);
    pointArg(L, 3, shape.x2, shape.y2);
    colorArg(L, 4, shape);
    shape.thickness = (int)luaL_optnumber(L, 5, 1);
    if (shape.thickness < 1) luaL_argerror(L, 5, "the thickness must be 1 or more");
    canvas.add(std::move(shape));
    return 0;
}

int Canvas::drawRect(lua_State* L, Canvas& canvas) {
    CanvasShape shape;
    int width = 0;
    int height = 0;
    pointArg(L, 2, shape.x1, shape.y1);
    pointArg(L, 3, width, height);
    shape.x2 = shape.x1 + width;
    shape.y2 = shape.y1 + height;
    colorArg(L, 4, shape);
    shape.kind = luaL_optboolean(L, 5, false) ? CanvasShape::Kind::FilledRect : CanvasShape::Kind::Rect;
    canvas.add(std::move(shape));
    return 0;
}

int Canvas::drawText(lua_State* L, Canvas& canvas) {
    CanvasShape shape;
    shape.kind = CanvasShape::Kind::Text;
    shape.text = luaL_checkstring(L, 2);
    pointArg(L, 3, shape.x1, shape.y1);
    colorArg(L, 4, shape);
    shape.textSize = (int)luaL_optnumber(L, 5, 0);
    if (shape.textSize < 0) luaL_argerror(L, 5, "the size must be 0 or more");
    canvas.add(std::move(shape));
    return 0;
}

int Canvas::drawImage(lua_State* L, Canvas& canvas) {
    size_t size = 0;
    void* data = luaL_checkbuffer(L, 2, &size);
    CanvasShape shape;
    shape.kind = CanvasShape::Kind::Image;
    pointArg(L, 3, shape.x1, shape.y1);
    auto image = std::make_shared<CanvasImage>();
    if (!decodeImage(data, size, *image)) luaL_argerror(L, 2, "the image couldn't be read, expected a PNG or a JPEG");
    int width = image->width;
    int height = image->height;
    if (!lua_isnoneornil(L, 4)) pointArg(L, 4, width, height);
    if (width <= 0 || height <= 0) luaL_argerror(L, 4, "the size must be more than 0 each way");
    shape.x2 = shape.x1 + width;
    shape.y2 = shape.y1 + height;
    shape.image = std::move(image);
    canvas.add(std::move(shape));
    return 0;
}

int Canvas::setClip(lua_State* L, Canvas& canvas) {
    if (lua_isnoneornil(L, 2) && lua_isnoneornil(L, 3)) {
        canvas.clip.reset();
        return 0;
    }
    int left = 0;
    int top = 0;
    int width = 0;
    int height = 0;
    pointArg(L, 2, left, top);
    pointArg(L, 3, width, height);
    if (width < 0 || height < 0) luaL_argerror(L, 3, "the size must be 0 or more each way");
    canvas.clip = std::array<int, 4>{ left, top, left + width, top + height };
    return 0;
}

int Canvas::clear(lua_State* L, Canvas& canvas) {
    (void)L;
    canvas.shapes.clear();
    canvas.clip.reset();
    if (canvas.native) canvas.native->redraw();
    return 0;
}

void Canvas::pushHandle(lua_State* L) {
    Handle<Canvas>::Push(L, shared_from_this());
}

void Canvas::readProperties(lua_State* L, int index) {
    readDescriptor<Canvas>(L, index, properties);
}

void Canvas::createNative(lua_State* L, Control* parent, size_t position) {
    (void)L;
    (void)position;
    native.reset(module->createCanvas(properties, nativeControl(*parent)));
    native->shapes = &shapes;
    native->redraw();

    std::weak_ptr<Control> weak = shared_from_this();
    native->onInput = [weak](PointerPhase phase, PointerData pointer) {
        std::shared_ptr<Control> control = weak.lock();
        if (!control || !static_cast<Canvas&>(*control).properties.Enabled) return;
        fireFromNative(weak, phaseEvent(phase), [pointer](lua_State* L) {
            pushPointer(L, pointer);
            return 1;
        });
    };
}

} // namespace Luwow::Gui::ControlNode
