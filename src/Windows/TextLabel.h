#pragma once

#include "ControlNodes/TextLabel.h"
#include <windows.h>

namespace Luwow::Gui {

class Window;

class TextLabel final : public ControlNode::TextLabel {
public:
    void createNative(Control* parent, size_t position) override;
    void destroyNative() override;
    void* getNativeHandle() const override { return hLabel; }
    void setBounds(int left, int top, int width, int height) override;

private:
    void setText(const std::string& text) override;

    Window* window = nullptr;
    HWND hLabel = nullptr;
};

} // namespace Luwow::Gui
