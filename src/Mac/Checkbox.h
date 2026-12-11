#pragma once

#include "ControlNodes/Checkbox.h"

namespace Luwow::Gui {

class Checkbox final : public ControlNode::Checkbox {
public:
    void createNative(Control* parent, size_t position) override;
    void destroyNative() override;
    void* getNativeHandle() const override { return nativeButton; }
    void setBounds(int left, int top, int width, int height) override;

    // From its target, as the user toggles it
    using ControlNode::Checkbox::toggled;

private:
    void setCaption(const std::string& caption) override;
    void setChecked(bool checked) override;
    bool isChecked() const override;

    void* nativeButton = nullptr;
    void* nativeTarget = nullptr;
};

} // namespace Luwow::Gui
