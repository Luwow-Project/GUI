#pragma once

#include "IGuiModule.h"

#include <gtkmm/notebook.h>
#include <sigc++/connection.h>
#include <vector>

namespace Luwow::Gui {

class Window;

// GTK's notebook, its tabs' pages in order as its pages
class Ribbon : public IRibbon {
public:
    Ribbon(const RibbonDescriptor& descriptor, IControl* parent);
    ~Ribbon() override;
    void* getNativeHandle() const override { return notebook->gobj(); }

    void setBounds(int left, int top, int width, int height) override;
    void insertTab(size_t index, IRibbonTab* tab) override;
    void removeTab(IRibbonTab* tab) override;
    void setSelected(int index) override;
    int getSelected() const override;
    void getPageSize(int& width, int& height) const override;

    Window* getWindow() const { return window; }
    Gtk::Notebook* getNotebook() const { return notebook; }

private:
    // Selects the tab wanted, kept within its tabs
    void select();
    // The tab wanted becomes the one selected, once its tabs are first put in, so a tab put in later where a tab
    // past its last was wanted isn't selected
    void settle();
    // Runs onSelectionChanged when the tab selected isn't the one it last ran for
    void changed();

    Window* window = nullptr;
    Gtk::Notebook* notebook = nullptr;
    std::vector<IRibbonTab*> tabs;
    sigc::connection switched;
    sigc::connection resized;
    // The 0-based tab set or picked last, which may be past its tabs while they're put in
    int wanted = 0;
    // The tab onSelectionChanged last ran for, -2 before it has
    int reported = -2;
    // The page size it last laid out for
    int pageWidth = -1;
    int pageHeight = -1;
};

} // namespace Luwow::Gui
