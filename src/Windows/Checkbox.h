#pragma once

#include "ControlNodes/Checkbox.h"
#include <windows.h>

namespace Luwow::Gui {

class Window;

class Checkbox final : public ControlNode::Checkbox {
public:
    void createNative(Control* parent, size_t position) override;
    void destroyNative() override;
    void* getNativeHandle() const override { return hCheck; }
    void setBounds(int left, int top, int width, int height) override;

private:
    void setCaption(const std::string& caption) override;
    void setChecked(bool checked) override;
    bool isChecked() const override;
    // BN_CLICKED when the user toggles it
    static void notified(Control& control, UINT code);

    Window* window = nullptr;
    HWND hCheck = nullptr;
    uint16_t id = 0;
};

} // namespace Luwow::Gui
