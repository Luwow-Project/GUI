#pragma once

#include "ControlNodes/TextArea.h"
#include <windows.h>

namespace Luwow::Gui {

class Window;

class TextArea final : public ControlNode::TextArea {
public:
    void createNative(Control* parent, size_t position) override;
    void destroyNative() override;
    void* getNativeHandle() const override { return hEdit; }
    void setBounds(int left, int top, int width, int height) override;

private:
    void setText(const std::string& text) override;
    std::string getText() const override;
    // EN_CHANGE as the user types
    static void notified(Control& control, UINT code);

    Window* window = nullptr;
    HWND hEdit = nullptr;
    uint16_t id = 0;
    bool updating = false;
};

} // namespace Luwow::Gui
