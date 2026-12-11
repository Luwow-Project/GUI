#pragma once

#include "ControlNodes/Button.h"

namespace Luwow::Gui {

class Button final : public ControlNode::Button {
public:
    void createNative(Control* parent, size_t position) override;
    void destroyNative() override;
    void* getNativeHandle() const override { return nativeButton; }
    void setBounds(int left, int top, int width, int height) override;

    // From its target, as the user presses it
    using ControlNode::Button::pressed;

private:
    void setCaption(const std::string& caption) override;

    void* nativeButton = nullptr;
    void* nativeTarget = nullptr;
};

} // namespace Luwow::Gui
