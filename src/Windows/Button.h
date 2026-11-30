#pragma once

#include "IGuiModule.h"
#include <windows.h>

namespace Luwow::Gui {

class Window;

class Button : public IButton {
public:
    Button(const ButtonDescriptor& descriptor, IControl* parent);
    ~Button();
    void* getNativeHandle() const override { return hButton; }

    void setCaption(const std::string& caption) override;
    void setBounds(int left, int top, int width, int height) override;

private:
    Window* window = nullptr;
    uint16_t id = 0;
    HWND hButton = nullptr;
};

} // namespace Luwow::Gui
