#pragma once

#include "ControlNodes/Ribbon.h"

#include <gtkmm/notebook.h>
#include <sigc++/connection.h>
#include <vector>

namespace Luwow::Gui {

class RibbonTab;

// GTK's notebook, its tabs' pages in order as its pages
class Ribbon final : public ControlNode::Ribbon {
public:
    void createNative(Control* parent, size_t position) override;
    void destroyNative() override;
    void* getNativeHandle() const override { return notebook->gobj(); }
    void setBounds(int left, int top, int width, int height) override;
    void getPageSize(int& width, int& height) const override;

    Gtk::Notebook* getNotebook() const { return notebook; }
    // A tab whose page was made, put in at the 0-based index among its tabs
    void insertTab(size_t index, RibbonTab& tab);
    // A tab whose page is gone, which is only compared
    void removeTab(RibbonTab& tab);

private:
    void setSelected(int index) override;
    int getSelected() const override;

    // Selects the tab wanted, kept within its tabs
    void select();
    // The tab wanted becomes the one selected, once its tabs are first put in, so a tab put in later where a tab
    // past its last was wanted isn't selected
    void settle();
    // Runs selectionChanged when the tab selected isn't the one it last ran for
    void changed();

    Gtk::Notebook* notebook = nullptr;
    // In order
    std::vector<RibbonTab*> tabs;
    sigc::connection switched;
    sigc::connection resizedConnection;
    // The 0-based tab set or picked last, which may be past its tabs while they're put in
    int wanted = 0;
    // The tab selectionChanged last ran for, -2 before it has
    int reported = -2;
    // The page size it last laid out for
    int pageWidth = -1;
    int pageHeight = -1;
};

} // namespace Luwow::Gui
