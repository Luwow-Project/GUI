#pragma once

#include "ControlNodes/Dropdown.h"

namespace Luwow::Gui {

class Dropdown final : public ControlNode::Dropdown {
public:
    void createNative(Control* parent, size_t position) override;
    void destroyNative() override;
    void* getNativeHandle() const override { return nativePopUp; }
    void setBounds(int left, int top, int width, int height) override;

    // From its target, as the user picks an item
    using ControlNode::Dropdown::selectionChanged;

private:
    void setItems(const std::vector<std::string>& items) override;
    void setSelected(int index) override;
    int getSelected() const override;

    void* nativePopUp = nullptr;
    void* nativeTarget = nullptr;
};

} // namespace Luwow::Gui
