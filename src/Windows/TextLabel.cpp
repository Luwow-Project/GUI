#include <windows.h>
#include "TextLabel.h"
#include "Window.h"
#include <stdexcept>

namespace Luwow::Gui {

TextLabel::TextLabel(const TextLabelDescriptor& descriptor, IControl* parent) {
    window = windowOf(parent);

    HWND hParent = hostOf(parent);
    hLabel = CreateWindowExA(
        WS_EX_TRANSPARENT,
        "STATIC",
        descriptor.Text.c_str(),
        WS_VISIBLE | WS_CHILD | WS_CLIPSIBLINGS | SS_LEFT,
        descriptor.Left,
        descriptor.Top,
        descriptor.Width,
        descriptor.Height,
        hParent,
        NULL,
        (HINSTANCE)GetWindowLongPtr(hParent, GWLP_HINSTANCE),
        NULL
    );
    if (!hLabel) {
        throw std::runtime_error("Failed to create text label");
    }
}

TextLabel::~TextLabel() {
    if (window->isOpen()) DestroyWindow(hLabel);
}

void TextLabel::setText(const std::string& text) {
    if (!window->isOpen()) return;
    SetWindowTextA(hLabel, text.c_str());
    // It draws no background, so what's behind it is drawn again for the old text to go
    RECT rect = {};
    GetClientRect(hLabel, &rect);
    redrawBehind(hLabel, rect);
}

void TextLabel::setBounds(int left, int top, int width, int height) {
    if (window->isOpen()) MoveWindow(hLabel, left, top, width, height, TRUE);
}

} // namespace Luwow::Gui
