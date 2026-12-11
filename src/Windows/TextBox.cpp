#include <windows.h>
#include <commctrl.h>
#include "TextBox.h"
#include "Window.h"
#include <stdexcept>
#include <vector>

namespace Luwow::Gui {

std::shared_ptr<ControlNode::TextBox> ControlNode::TextBox::create() {
    return std::make_shared<Gui::TextBox>();
}

LRESULT CALLBACK TextBox::EnterProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam, UINT_PTR id, DWORD_PTR data) {
    (void)id;
    if (message == WM_CHAR && wParam == VK_RETURN) return 0;
    if (message == WM_KEYDOWN && wParam == VK_RETURN) {
        reinterpret_cast<TextBox*>(data)->committed(true);
        return 0;
    }
    return DefSubclassProc(hWnd, message, wParam, lParam);
}

void TextBox::notified(Control& control, UINT code) {
    auto& textBox = static_cast<TextBox&>(control);
    if (code == EN_CHANGE) textBox.textChanged();
    else if (code == EN_KILLFOCUS) textBox.committed(false);
}

void TextBox::createNative(Control* parent, size_t position) {
    (void)position;
    window = windowOf(*parent);

    id = window->registerControl(*this, notified);

    HWND hParent = hostOf(*parent);
    hEdit = CreateWindowExA(
        WS_EX_CLIENTEDGE,
        "EDIT",
        properties.Text.c_str(),
        WS_TABSTOP | WS_VISIBLE | WS_CHILD | WS_CLIPSIBLINGS | ES_AUTOHSCROLL | ES_LEFT,
        properties.Left,
        properties.Top,
        properties.Width,
        properties.Height,
        hParent,
        (HMENU)(UINT_PTR)id,
        (HINSTANCE)GetWindowLongPtr(hParent, GWLP_HINSTANCE),
        NULL
    );
    if (!hEdit) {
        window->unregisterControl(id);
        throw std::runtime_error("Failed to create text box");
    }
    SetWindowSubclass(hEdit, EnterProc, 0, (DWORD_PTR)this);
}

void TextBox::destroyNative() {
    window->unregisterControl(id);
    if (!window->isOpen()) return;
    RemoveWindowSubclass(hEdit, EnterProc, 0);
    DestroyWindow(hEdit);
}

void TextBox::setText(const std::string& text) {
    if (!window->isOpen()) return;
    updating = true;
    SetWindowTextA(hEdit, text.c_str());
    updating = false;
}

std::string TextBox::getText() const {
    if (!window->isOpen()) return {};
    int length = GetWindowTextLengthA(hEdit);
    if (length <= 0) return {};
    std::vector<char> buffer(static_cast<size_t>(length) + 1);
    GetWindowTextA(hEdit, buffer.data(), length + 1);
    return std::string(buffer.data(), static_cast<size_t>(length));
}

void TextBox::setBounds(int left, int top, int width, int height) {
    if (window->isOpen()) MoveWindow(hEdit, left, top, width, height, TRUE);
}

} // namespace Luwow::Gui
