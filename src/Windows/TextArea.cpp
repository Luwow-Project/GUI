#include <windows.h>
#include "ControlNodes/TextArea.h"
#include "Window.h"
#include <stdexcept>
#include <string>
#include <vector>

namespace Luwow::Gui {

namespace {

void notified(Control& control, UINT code) {
    if (code == EN_CHANGE) static_cast<TextArea&>(control).textChanged();
}

std::string toControl(const std::string& text) {
    std::string converted;
    converted.reserve(text.size());
    for (size_t i = 0; i < text.size(); ++i) {
        if (text[i] == '\n' && (i == 0 || text[i - 1] != '\r')) converted += '\r';
        converted += text[i];
    }
    return converted;
}

std::string fromControl(std::string text) {
    size_t kept = 0;
    for (size_t i = 0; i < text.size(); ++i) {
        if (text[i] != '\r' || i + 1 == text.size() || text[i + 1] != '\n') text[kept++] = text[i];
    }
    text.resize(kept);
    return text;
}

} // namespace

void TextArea::createNative(Control* parent, size_t position) {
    (void)position;
    window = Window::containing(*parent);

    id = window->registerControl(*this, notified);

    HWND hParent = hostOf(*parent);
    hEdit = CreateWindowExA(
        WS_EX_CLIENTEDGE,
        "EDIT",
        toControl(properties.Text).c_str(),
        WS_TABSTOP | WS_VISIBLE | WS_CHILD | WS_CLIPSIBLINGS | WS_VSCROLL | ES_MULTILINE | ES_AUTOVSCROLL | ES_WANTRETURN | ES_LEFT,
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
        throw std::runtime_error("Failed to create text area");
    }
}

void TextArea::destroyNative() {
    window->unregisterControl(id);
    if (window->isOpen()) destroyControl(hEdit);
}

void* TextArea::getNativeHandle() const {
    return hEdit;
}

void TextArea::setText(const std::string& text) {
    if (!window->isOpen()) return;
    updating = true;
    SetWindowTextA(hEdit, toControl(text).c_str());
    updating = false;
}

std::string TextArea::getText() const {
    if (!window->isOpen()) return {};
    int length = GetWindowTextLengthA(hEdit);
    if (length <= 0) return {};
    std::vector<char> buffer(static_cast<size_t>(length) + 1);
    GetWindowTextA(hEdit, buffer.data(), length + 1);
    return fromControl(std::string(buffer.data(), static_cast<size_t>(length)));
}

void TextArea::setBounds(int left, int top, int width, int height) {
    if (window->isOpen()) MoveWindow(hEdit, left, top, width, height, TRUE);
}

} // namespace Luwow::Gui
