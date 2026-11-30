#pragma once

#include "IGuiModule.h"

#include <gtkmm/layout.h>
#include <string>

namespace Luwow::Gui {

class Window;
class Ribbon;

// A ribbon tab's page, a layout its groups are put in, which the ribbon puts in its notebook
class RibbonTab : public IRibbonTab {
public:
    RibbonTab(const RibbonTabDescriptor& descriptor, IControl* parent);
    ~RibbonTab() override;
    void* getNativeHandle() const override { return page->gobj(); }

    void setTitle(const std::string& title) override;

    Window* getWindow() const { return window; }
    Gtk::Layout* getPage() const { return page; }
    const std::string& getTitle() const { return title; }

private:
    Window* window = nullptr;
    Ribbon* ribbon = nullptr;
    Gtk::Layout* page = nullptr;
    std::string title;
};

} // namespace Luwow::Gui
