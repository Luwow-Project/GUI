#pragma once

#include "IGuiModule.h"
#include <windows.h>

namespace Luwow::Gui {

class Window;

// The common controls' progress bar, a marquee while it's indeterminate
class ProgressBar : public IProgressBar {
public:
    ProgressBar(const ProgressBarDescriptor& descriptor, IControl* parent);
    ~ProgressBar();
    void* getNativeHandle() const override { return hBar; }

    void setValue(double value) override;
    void setIndeterminate(bool indeterminate) override;
    void setBounds(int left, int top, int width, int height) override;

private:
    Window* window = nullptr;
    HWND hBar = nullptr;
    double value = 0;
};

} // namespace Luwow::Gui
