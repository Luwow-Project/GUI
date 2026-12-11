#pragma once

#include "ControlNodes/Dropdown.h"
#include <windows.h>

namespace Luwow::Gui {

class Window;

class Dropdown final : public ControlNode::Dropdown {
public:
    void createNative(Control* parent, size_t position) override;
    void destroyNative() override;
    void* getNativeHandle() const override { return hCombo; }
    void setBounds(int left, int top, int width, int height) override;

private:
    void setItems(const std::vector<std::string>& items) override;
    void setSelected(int index) override;
    int getSelected() const override;
    // CBN_SELCHANGE when the user picks an item
    static void notified(Control& control, UINT code);

    Window* window = nullptr;
    HWND hCombo = nullptr;
    uint16_t id = 0;
};

} // namespace Luwow::Gui
