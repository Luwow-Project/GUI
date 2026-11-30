#pragma once

#include "IGuiModule.h"

namespace Luwow::Gui {

class Window;

// macOS's bar progress indicator, animated while it's indeterminate
class ProgressBar : public IProgressBar {
public:
    ProgressBar(const ProgressBarDescriptor& descriptor, IControl* parent);
    ~ProgressBar() override;
    void* getNativeHandle() const override { return nativeView; }

    void setValue(double value) override;
    void setIndeterminate(bool indeterminate) override;
    void setBounds(int left, int top, int width, int height) override;

private:
    Window* window = nullptr;
    void* nativeView = nullptr;
};

} // namespace Luwow::Gui
