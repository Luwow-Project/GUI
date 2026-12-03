#pragma once

#include "IGuiModule.h"

namespace Luwow::Gui {

class Window;

class MenuBar : public IMenuBar {
public:
    explicit MenuBar(IWindow* parent);
    ~MenuBar() override;
    void* getNativeHandle() const override { return nativeMainMenu; }

    void insertMenu(size_t index, IMenu* menu) override;

private:
    Window* window = nullptr;
    void* nativeMainMenu = nullptr;
};

void* defaultMainMenu();

} // namespace Luwow::Gui
