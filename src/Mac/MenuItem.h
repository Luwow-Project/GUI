#pragma once

#include "ControlNodes/MenuItem.h"

namespace Luwow::Gui {

class MenuItem final : public ControlNode::MenuItem {
public:
    void createNative(Control* parent, size_t position) override;
    void destroyNative() override;
    void* getNativeHandle() const override { return nativeMenuItem; }

    void* getNativeMenuItem() const { return nativeMenuItem; }
    // From its target, as the user picks it
    using ControlNode::MenuItem::selected;

private:
    void setTitle(const std::string& title) override;

    void* nativeMenuItem = nullptr;
    void* nativeTarget = nullptr;
};

} // namespace Luwow::Gui
