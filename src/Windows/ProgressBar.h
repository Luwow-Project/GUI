#pragma once

#include "ControlNodes/ProgressBar.h"
#include <windows.h>

namespace Luwow::Gui {

class Window;

// The common controls' progress bar, a marquee while it's indeterminate
class ProgressBar final : public ControlNode::ProgressBar {
public:
    void createNative(Control* parent, size_t position) override;
    void destroyNative() override;
    void* getNativeHandle() const override { return hBar; }
    void setBounds(int left, int top, int width, int height) override;

private:
    void setValue(double value) override;
    void setIndeterminate(bool indeterminate) override;

    Window* window = nullptr;
    HWND hBar = nullptr;
};

} // namespace Luwow::Gui
