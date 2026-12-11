#include "Window.h"
#include <stdexcept>
#include <string>

namespace Luwow::Gui {

std::shared_ptr<ControlNode::Window> ControlNode::Window::create() {
    return std::make_shared<Gui::Window>();
}

Window* windowOf(Control& parent) {
    return static_cast<Window*>(ControlNode::Window::containing(parent));
}

HWND hostOf(Control& parent) {
    return (HWND)parent.getNativeHandle();
}

void Window::createNative(Control* parent, size_t position) {
    (void)parent;
    (void)position;
    hWnd = CreateWindowExA(
        WS_EX_CLIENTEDGE,
        "LuwowWindow",
        properties.Title.c_str(),
        WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN,
        properties.Left,
        properties.Top,
        properties.Width,
        properties.Height,
        NULL,
        NULL,
        GetModuleHandle(NULL),
        NULL
    );

    if (hWnd == NULL) {
        throw std::runtime_error("Failed to create window");
    }

    SetWindowLongPtr(hWnd, GWLP_USERDATA, (LONG_PTR)this);
    opened();
}

void Window::destroyNative() {
    if (!hWnd) return;
    HWND destroying = hWnd;
    SetWindowLongPtr(destroying, GWLP_USERDATA, 0);
    destroyed();
    DestroyWindow(destroying);
}

void Window::getContentSize(int& width, int& height) const {
    RECT client = {};
    if (hWnd) GetClientRect(hWnd, &client);
    width = client.right;
    height = client.bottom;
}

uint16_t Window::registerControl(Control& control, Notified notified) {
    uint16_t id = nextControlId++;
    controls[id] = { &control, notified };
    return id;
}

void Window::unregisterControl(uint16_t id) {
    controls.erase(id);
}

void Window::notify(uint16_t id, UINT code) {
    auto it = controls.find(id);
    if (it == controls.end()) return;
    Registered registered = it->second;
    registered.notified(*registered.control, code);
}

void Window::show() {
    if (!hWnd) return;
    if (!shown) {
        shown = true;
        windowShown();
    }
    ShowWindow(hWnd, SW_SHOW);
}

void Window::destroyed() {
    hWnd = NULL;
    if (shown) {
        shown = false;
        windowClosed();
        closed();
    }
}

void Window::close() {
    if (hWnd) DestroyWindow(hWnd);
}

void Window::setTitle(const std::string& title) {
    if (hWnd) SetWindowTextA(hWnd, title.c_str());
}

void Window::setBounds(int left, int top, int width, int height) {
    if (hWnd) MoveWindow(hWnd, left, top, width, height, TRUE);
}

// A minimized window's bounds are the ones it's restored to
void Window::getBounds(int& left, int& top, int& width, int& height) const {
    if (!hWnd) return;
    RECT rect = {};
    if (IsIconic(hWnd)) {
        WINDOWPLACEMENT placement = {};
        placement.length = sizeof(WINDOWPLACEMENT);
        if (!GetWindowPlacement(hWnd, &placement)) return;
        rect = placement.rcNormalPosition;
    } else if (!GetWindowRect(hWnd, &rect)) {
        return;
    }
    left = rect.left;
    top = rect.top;
    width = rect.right - rect.left;
    height = rect.bottom - rect.top;
}

} // namespace Luwow::Gui
