#pragma once

#include "ControlNodes/MenuItem.h"
#include <windows.h>

namespace Luwow::Gui {

class Window;

class MenuItem final : public ControlNode::MenuItem {
public:
    void createNative(Control* parent, size_t position) override;
    void destroyNative() override;
    void* getNativeHandle() const override { return owner; }

    uint16_t getId() const { return id; }
    // The menu it was put in
    void attach(HMENU owner) { this->owner = owner; }

private:
    void setTitle(const std::string& title) override;
    // A menu's command, BN_CLICKED's code, when the user picks it
    static void notified(Control& control, UINT code);

    Window* window = nullptr;
    HMENU owner = nullptr;
    uint16_t id = 0;
};

} // namespace Luwow::Gui
