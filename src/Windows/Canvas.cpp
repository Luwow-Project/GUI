// std::min and std::max rather than the macros
#define NOMINMAX
#include <windows.h>
#include <windowsx.h>
#include "Canvas.h"
#include "Window.h"
#include <algorithm>
#include <stdexcept>

namespace Luwow::Gui {

namespace {

const char* const CanvasClass = "LuwowCanvas";

POINT clientPoint(LPARAM lParam) {
    return { GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam) };
}

POINT screenToClient(HWND hWnd, LPARAM lParam) {
    POINT point = clientPoint(lParam);
    ScreenToClient(hWnd, &point);
    return point;
}

void drawImage(HDC dc, const CanvasShape& shape) {
    const CanvasImage& image = *shape.image;
    BITMAPINFO info = {};
    info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    info.bmiHeader.biWidth = image.width;
    // Its rows from the top
    info.bmiHeader.biHeight = -image.height;
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 32;
    info.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    HBITMAP bitmap = CreateDIBSection(dc, &info, DIB_RGB_COLORS, &bits, NULL, 0);
    if (!bitmap) return;
    memcpy(bits, image.pixels.data(), image.pixels.size());
    HDC source = CreateCompatibleDC(dc);
    HGDIOBJ previous = SelectObject(source, bitmap);
    BLENDFUNCTION blend = { AC_SRC_OVER, 0, 255, AC_SRC_ALPHA };
    AlphaBlend(dc, shape.x1, shape.y1, shape.x2 - shape.x1, shape.y2 - shape.y1, source, 0, 0, image.width, image.height, blend);
    SelectObject(source, previous);
    DeleteDC(source);
    DeleteObject(bitmap);
}

// The part of the canvas a shape covers
RECT boundsOf(HDC dc, const CanvasShape& shape) {
    RECT bounds = { std::min(shape.x1, shape.x2), std::min(shape.y1, shape.y2), std::max(shape.x1, shape.x2), std::max(shape.y1, shape.y2) };
    if (shape.kind == CanvasShape::Kind::Text) {
        SIZE size = {};
        GetTextExtentPoint32A(dc, shape.text.c_str(), (int)shape.text.size(), &size);
        bounds = { shape.x1, shape.y1, shape.x1 + size.cx, shape.y1 + size.cy };
        InflateRect(&bounds, 1, 1);
    } else if (shape.kind == CanvasShape::Kind::Line || shape.kind == CanvasShape::Kind::Rect) {
        InflateRect(&bounds, shape.thickness + 1, shape.thickness + 1);
    }
    return bounds;
}

// A mouse's, which reports no pressure or angle
PointerData pointerAt(PointerData::source source, POINT point) {
    return { .src = source, .pos = { .x = (int)point.x, .y = (int)point.y } };
}

// A touch's or a pen's, with its pressure and angle where the device reports them. Windows' pressure is from 0 to
// 1024, and its angles are in degrees.
bool pointerInfo(WPARAM wParam, POINT point, PointerData& pointer) {
    UINT32 id = GET_POINTERID_WPARAM(wParam);
    POINTER_INPUT_TYPE type = PT_POINTER;
    if (!GetPointerType(id, &type)) return false;
    pointer = pointerAt(PointerData::Button1, point);
    if (type == PT_TOUCH) {
        POINTER_TOUCH_INFO info = {};
        if (GetPointerTouchInfo(id, &info)) {
            if (info.touchMask & TOUCH_MASK_PRESSURE) pointer.pressure = std::clamp(info.pressure / 1024.0f, 0.0f, 1.0f);
            if (info.touchMask & TOUCH_MASK_ORIENTATION) pointer.angle = (int)(info.orientation % 360);
        }
        return true;
    }
    if (type == PT_PEN) {
        POINTER_PEN_INFO info = {};
        if (GetPointerPenInfo(id, &info)) {
            if (info.penMask & PEN_MASK_PRESSURE) pointer.pressure = std::clamp(info.pressure / 1024.0f, 0.0f, 1.0f);
            if (info.penMask & PEN_MASK_ROTATION) pointer.angle = (int)(info.rotation % 360);
        }
        return true;
    }
    return false;
}

} // namespace

Canvas::Canvas(const CanvasDescriptor& descriptor, IControl* parent) {
    window = windowOf(parent);

    static bool registered = [] {
        WNDCLASSEXA canvasClass = {};
        canvasClass.cbSize = sizeof(WNDCLASSEXA);
        canvasClass.lpfnWndProc = Proc;
        canvasClass.hInstance = GetModuleHandle(NULL);
        canvasClass.hCursor = LoadCursor(NULL, IDC_ARROW);
        canvasClass.hbrBackground = NULL;
        canvasClass.lpszClassName = CanvasClass;
        return RegisterClassExA(&canvasClass) != 0;
    }();
    (void)registered;

    hCanvas = CreateWindowExA(
        0,
        CanvasClass,
        "",
        WS_VISIBLE | WS_CHILD | WS_CLIPSIBLINGS | WS_CLIPCHILDREN,
        descriptor.Left,
        descriptor.Top,
        descriptor.Width,
        descriptor.Height,
        hostOf(parent),
        NULL,
        GetModuleHandle(NULL),
        NULL
    );
    if (!hCanvas) {
        throw std::runtime_error("Failed to create canvas");
    }
    SetWindowLongPtr(hCanvas, GWLP_USERDATA, (LONG_PTR)this);
}

Canvas::~Canvas() {
    releaseBacking();
    if (!window->isOpen()) return;
    SetWindowLongPtr(hCanvas, GWLP_USERDATA, 0);
    DestroyWindow(hCanvas);
}

void Canvas::setBounds(int left, int top, int width, int height) {
    if (window->isOpen()) MoveWindow(hCanvas, left, top, width, height, TRUE);
}

void Canvas::redraw() {
    stale = true;
    if (window->isOpen()) show(NULL);
}

// Drawn on its bitmap while that's up to date, otherwise all of it is drawn when it's next painted
void Canvas::drawShape(const CanvasShape& shape) {
    if (!window->isOpen()) return;
    RECT client = {};
    GetClientRect(hCanvas, &client);
    if (stale || !backing || client.right != backingWidth || client.bottom != backingHeight) {
        redraw();
        return;
    }
    RECT bounds = paintShape(backing, shape);
    show(&bounds);
}

void Canvas::show(const RECT* area) {
    InvalidateRect(hCanvas, area, FALSE);
    RECT shown = {};
    if (area) shown = *area;
    else GetClientRect(hCanvas, &shown);
    MapWindowPoints(hCanvas, NULL, (POINT*)&shown, 2);
    for (HWND sibling = GetWindow(hCanvas, GW_HWNDFIRST); sibling; sibling = GetWindow(sibling, GW_HWNDNEXT)) {
        RECT siblingRect = {};
        RECT overlap = {};
        if (sibling == hCanvas || !(GetWindowLongPtr(sibling, GWL_EXSTYLE) & WS_EX_TRANSPARENT)) continue;
        GetWindowRect(sibling, &siblingRect);
        if (!IntersectRect(&overlap, &shown, &siblingRect)) continue;
        MapWindowPoints(NULL, sibling, (POINT*)&overlap, 2);
        InvalidateRect(sibling, &overlap, FALSE);
    }
}

// Made again at the canvas's size when it's resized
void Canvas::updateBacking() {
    RECT client = {};
    GetClientRect(hCanvas, &client);
    if (!backing || client.right != backingWidth || client.bottom != backingHeight) {
        releaseBacking();
        HDC screen = GetDC(NULL);
        backing = CreateCompatibleDC(screen);
        backingBitmap = CreateCompatibleBitmap(screen, std::max(client.right, (LONG)1), std::max(client.bottom, (LONG)1));
        ReleaseDC(NULL, screen);
        backingPrevious = SelectObject(backing, backingBitmap);
        backingWidth = client.right;
        backingHeight = client.bottom;
        stale = true;
    }
    if (!stale) return;
    FillRect(backing, &client, GetSysColorBrush(COLOR_WINDOW));
    paint(backing);
    stale = false;
}

void Canvas::releaseBacking() {
    if (!backing) return;
    SelectObject(backing, backingPrevious);
    DeleteObject(backingBitmap);
    DeleteDC(backing);
    backing = NULL;
    backingBitmap = NULL;
}

void Canvas::paint(HDC dc) const {
    if (!shapes) return;
    for (const CanvasShape& shape : *shapes) paintShape(dc, shape);
}

RECT Canvas::paintShape(HDC dc, const CanvasShape& shape) const {
    int saved = SaveDC(dc);
    if (shape.clipped) IntersectClipRect(dc, shape.clipLeft, shape.clipTop, shape.clipRight, shape.clipBottom);
    SetBkMode(dc, TRANSPARENT);
    HFONT shapeFont = shape.textSize > 0 ? messageFont(shape.textSize) : font;
    HGDIOBJ previousFont = SelectObject(dc, shapeFont ? (HGDIOBJ)shapeFont : GetStockObject(DEFAULT_GUI_FONT));
    RECT bounds = boundsOf(dc, shape);
    COLORREF color = RGB(shape.red, shape.green, shape.blue);
    if (shape.kind == CanvasShape::Kind::FilledRect) {
        HBRUSH brush = CreateSolidBrush(color);
        RECT rect = { shape.x1, shape.y1, shape.x2, shape.y2 };
        FillRect(dc, &rect, brush);
        DeleteObject(brush);
    } else if (shape.kind == CanvasShape::Kind::Image) {
        drawImage(dc, shape);
    } else if (shape.kind == CanvasShape::Kind::Text) {
        SetTextColor(dc, color);
        TextOutA(dc, shape.x1, shape.y1, shape.text.c_str(), (int)shape.text.size());
    } else {
        HPEN pen = CreatePen(PS_SOLID, shape.thickness, color);
        HGDIOBJ previousPen = SelectObject(dc, pen);
        if (shape.kind == CanvasShape::Kind::Line) {
            MoveToEx(dc, shape.x1, shape.y1, NULL);
            LineTo(dc, shape.x2, shape.y2);
        } else {
            HGDIOBJ previousBrush = SelectObject(dc, GetStockObject(NULL_BRUSH));
            Rectangle(dc, shape.x1, shape.y1, shape.x2, shape.y2);
            SelectObject(dc, previousBrush);
        }
        SelectObject(dc, previousPen);
        DeleteObject(pen);
    }
    SelectObject(dc, previousFont);
    RestoreDC(dc, saved);
    if (shape.clipped) {
        RECT clip = { shape.clipLeft, shape.clipTop, shape.clipRight, shape.clipBottom };
        IntersectRect(&bounds, &bounds, &clip);
    }
    return bounds;
}

void Canvas::press(PointerData::source button, POINT point) {
    pressed[button == PointerData::Button2] = true;
    if (GetForegroundWindow() == GetAncestor(hCanvas, GA_ROOT)) SetFocus(hCanvas);
    SetCapture(hCanvas);
    input(PointerPhase::Down, pointerAt(button, point));
}

void Canvas::release(PointerData::source button, POINT point) {
    bool& isPressed = pressed[button == PointerData::Button2];
    if (!isPressed) return;
    isPressed = false;
    if (!pressed[0] && !pressed[1]) ReleaseCapture();
    input(PointerPhase::Up, pointerAt(button, point));
}

// With the button held, Button2 only when it's the right one alone, and Button1 while none is
void Canvas::moved(POINT point) {
    if (point.x == lastMove.x && point.y == lastMove.y) return;
    lastMove = point;
    input(PointerPhase::Move, pointerAt(pressed[1] && !pressed[0] ? PointerData::Button2 : PointerData::Button1, point));
}

void Canvas::captureLost() {
    POINT point = {};
    GetCursorPos(&point);
    ScreenToClient(hCanvas, &point);
    bool ended[2] = { pressed[0], pressed[1] };
    pressed[0] = pressed[1] = false;
    std::function<void(PointerPhase, PointerData)> handler = onInput;
    if (!handler) return;
    if (ended[0]) handler(PointerPhase::Up, pointerAt(PointerData::Button1, point));
    if (ended[1]) handler(PointerPhase::Up, pointerAt(PointerData::Button2, point));
}

LRESULT CALLBACK Canvas::Proc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam) {
    auto* canvas = (Canvas*)GetWindowLongPtr(hWnd, GWLP_USERDATA);
    if (!canvas) return DefWindowProc(hWnd, message, wParam, lParam);
    switch (message) {
        // Its bitmap, background and all, is copied, so it's never seen half drawn
        case WM_ERASEBKGND:
            return 1;
        case WM_PAINT: {
            PAINTSTRUCT paintStruct = {};
            HDC dc = BeginPaint(hWnd, &paintStruct);
            canvas->updateBacking();
            const RECT& area = paintStruct.rcPaint;
            BitBlt(dc, area.left, area.top, area.right - area.left, area.bottom - area.top, canvas->backing, area.left, area.top, SRCCOPY);
            EndPaint(hWnd, &paintStruct);
            return 0;
        }
        // Its text's, which TextSize sets
        case WM_SETFONT:
            canvas->font = (HFONT)wParam;
            canvas->stale = true;
            if (LOWORD(lParam)) canvas->redraw();
            return 0;
        case WM_GETFONT:
            return (LRESULT)canvas->font;
        // Drawing it somewhere else
        case WM_PRINTCLIENT:
            canvas->updateBacking();
            BitBlt((HDC)wParam, 0, 0, canvas->backingWidth, canvas->backingHeight, canvas->backing, 0, 0, SRCCOPY);
            return 0;
        case WM_LBUTTONDOWN:
            canvas->press(PointerData::Button1, clientPoint(lParam));
            return 0;
        case WM_RBUTTONDOWN:
            canvas->press(PointerData::Button2, clientPoint(lParam));
            return 0;
        case WM_LBUTTONUP:
            canvas->release(PointerData::Button1, clientPoint(lParam));
            return 0;
        case WM_RBUTTONUP:
            canvas->release(PointerData::Button2, clientPoint(lParam));
            return 0;
        case WM_MOUSEMOVE:
            canvas->moved(clientPoint(lParam));
            return 0;
        case WM_CAPTURECHANGED:
            if ((HWND)lParam != hWnd) canvas->captureLost();
            return 0;
        case WM_MOUSEWHEEL:
        case WM_MOUSEHWHEEL: {
            int turn = GET_WHEEL_DELTA_WPARAM(wParam) > 0 ? 1 : -1;
            if (message == WM_MOUSEWHEEL) canvas->scrolled(0, turn);
            else canvas->scrolled(turn, 0);
            return 0;
        }
        // Touches and pens are Button1, with their pressure and angle. Handling them keeps Windows from making mouse
        // messages of them too. A pen moving over the canvas without touching it moves like the mouse.
        case WM_POINTERDOWN:
        case WM_POINTERUPDATE:
        case WM_POINTERUP: {
            PointerData pointer;
            if (!pointerInfo(wParam, screenToClient(hWnd, lParam), pointer)) break;
            PointerPhase phase = message == WM_POINTERDOWN ? PointerPhase::Down
                : message == WM_POINTERUP ? PointerPhase::Up : PointerPhase::Move;
            canvas->input(phase, pointer);
            return 0;
        }
    }
    return DefWindowProc(hWnd, message, wParam, lParam);
}

} // namespace Luwow::Gui
