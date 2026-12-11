#pragma once

#include "ControlNodes/Button.h"
#include <windows.h>

namespace Luwow::Gui {

class Window;

class Button final : public ControlNode::Button {
public:
    void createNative(Control* parent, size_t position) override;
    void destroyNative() override;
    void* getNativeHandle() const override { return hButton; }
    void setBounds(int left, int top, int width, int height) override;

private:
    void setCaption(const std::string& caption) override;
    // BN_CLICKED when it's pressed
    static void notified(Control& control, UINT code);

    Window* window = nullptr;
    HWND hButton = nullptr;
    uint16_t id = 0;
};

} // namespace Luwow::Gui
