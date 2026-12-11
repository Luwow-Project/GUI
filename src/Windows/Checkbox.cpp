#include <windows.h>
#include "Checkbox.h"
#include "Window.h"
#include <stdexcept>

namespace Luwow::Gui {

std::shared_ptr<ControlNode::Checkbox> ControlNode::Checkbox::create() {
    return std::make_shared<Gui::Checkbox>();
}

void Checkbox::createNative(Control* parent, size_t position) {
    (void)position;
    window = windowOf(*parent);

    id = window->registerControl(*this, notified);

    HWND hParent = hostOf(*parent);
    hCheck = CreateWindowExA(
        0,
        "BUTTON",
        properties.Caption.c_str(),
        WS_TABSTOP | WS_VISIBLE | WS_CHILD | WS_CLIPSIBLINGS | BS_AUTOCHECKBOX,
        properties.Left,
        properties.Top,
        properties.Width,
        properties.Height,
        hParent,
        (HMENU)(UINT_PTR)id,
        (HINSTANCE)GetWindowLongPtr(hParent, GWLP_HINSTANCE),
        NULL
    );
    if (!hCheck) {
        window->unregisterControl(id);
        throw std::runtime_error("Failed to create check box");
    }
    setChecked(properties.Checked);
}

void Checkbox::destroyNative() {
    window->unregisterControl(id);
    if (window->isOpen()) DestroyWindow(hCheck);
}

void Checkbox::setCaption(const std::string& caption) {
    if (window->isOpen()) SetWindowTextA(hCheck, caption.c_str());
}

void Checkbox::setChecked(bool checked) {
    if (window->isOpen()) SendMessageA(hCheck, BM_SETCHECK, checked ? BST_CHECKED : BST_UNCHECKED, 0);
}

bool Checkbox::isChecked() const {
    return window->isOpen() && SendMessageA(hCheck, BM_GETCHECK, 0, 0) == BST_CHECKED;
}

void Checkbox::setBounds(int left, int top, int width, int height) {
    if (window->isOpen()) MoveWindow(hCheck, left, top, width, height, TRUE);
}

void Checkbox::notified(Control& control, UINT code) {
    if (code == BN_CLICKED) static_cast<Checkbox&>(control).toggled();
}

} // namespace Luwow::Gui
