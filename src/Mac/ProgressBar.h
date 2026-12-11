#pragma once

#include "ControlNodes/ProgressBar.h"

namespace Luwow::Gui {

// macOS's bar progress indicator, animated while it's indeterminate
class ProgressBar final : public ControlNode::ProgressBar {
public:
    void createNative(Control* parent, size_t position) override;
    void destroyNative() override;
    void* getNativeHandle() const override { return nativeView; }
    void setBounds(int left, int top, int width, int height) override;

private:
    void setValue(double value) override;
    void setIndeterminate(bool indeterminate) override;

    void* nativeView = nullptr;
};

} // namespace Luwow::Gui
