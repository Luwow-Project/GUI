#pragma once

#include "ControlNodes/TextBox.h"
#include <windows.h>

namespace Luwow::Gui {

class Window;

class TextBox final : public ControlNode::TextBox {
public:
    void createNative(Control* parent, size_t position) override;
    void destroyNative() override;
    void* getNativeHandle() const override { return hEdit; }
    void setBounds(int left, int top, int width, int height) override;

private:
    void setText(const std::string& text) override;
    std::string getText() const override;
    // EN_CHANGE as the user types, and EN_KILLFOCUS as it loses the focus
    static void notified(Control& control, UINT code);
    // Its edit control's subclass, which commits it on Enter
    static LRESULT CALLBACK EnterProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam, UINT_PTR id, DWORD_PTR data);

    Window* window = nullptr;
    HWND hEdit = nullptr;
    uint16_t id = 0;
    bool updating = false;
};

} // namespace Luwow::Gui
