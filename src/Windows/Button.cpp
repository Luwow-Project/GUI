#include <windows.h>
#include "ControlNodes/Button.h"
#include "Window.h"
#include <stdexcept>

namespace Luwow::Gui {

namespace {

void notified(Control& control, UINT code) {
    if (code == BN_CLICKED) static_cast<Button&>(control).pressed();
}

} // namespace

void Button::createNative(Control* parent, size_t position) {
    (void)position;
    window = Window::containing(*parent);

    id = window->registerControl(*this, notified);

    HWND hParent = hostOf(*parent);
    hButton = CreateWindowExA(
        0,
        "BUTTON",
        properties.Caption.c_str(),
        WS_TABSTOP | WS_VISIBLE | WS_CHILD | WS_CLIPSIBLINGS | BS_DEFPUSHBUTTON,
        properties.Left,
        properties.Top,
        properties.Width,
        properties.Height,
        hParent,
        (HMENU)(UINT_PTR)id,
        (HINSTANCE)GetWindowLongPtr(hParent, GWLP_HINSTANCE),
        NULL
    );
    if (!hButton) {
        window->unregisterControl(id);
        throw std::runtime_error("Failed to create button");
    }
}

void Button::destroyNative() {
    window->unregisterControl(id);
    if (window->isOpen()) destroyControl(hButton);
}

void* Button::getNativeHandle() const {
    return hButton;
}

void Button::setCaption(const std::string& caption) {
    if (window->isOpen()) SetWindowTextA(hButton, caption.c_str());
}

void Button::setBounds(int left, int top, int width, int height) {
    if (window->isOpen()) MoveWindow(hButton, left, top, width, height, TRUE);
}

} // namespace Luwow::Gui
