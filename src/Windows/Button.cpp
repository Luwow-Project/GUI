#include <windows.h>
#include "Button.h"
#include "Window.h"
#include <stdexcept>

namespace Luwow::Gui {

std::shared_ptr<ControlNode::Button> ControlNode::Button::create() {
    return std::make_shared<Gui::Button>();
}

void Button::createNative(Control* parent, size_t position) {
    (void)position;
    window = windowOf(*parent);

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
    if (window->isOpen()) DestroyWindow(hButton);
}

void Button::setCaption(const std::string& caption) {
    if (window->isOpen()) SetWindowTextA(hButton, caption.c_str());
}

void Button::setBounds(int left, int top, int width, int height) {
    if (window->isOpen()) MoveWindow(hButton, left, top, width, height, TRUE);
}

void Button::notified(Control& control, UINT code) {
    if (code == BN_CLICKED) static_cast<Button&>(control).pressed();
}

} // namespace Luwow::Gui
