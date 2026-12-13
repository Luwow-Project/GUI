#include "Ribbon.h"
#include "Window.h"

#include <algorithm>

namespace Luwow::Gui {

namespace {

// Runs selectionChanged when the tab selected isn't the one it last ran for
void changed(Ribbon& ribbon) {
    int selected = ribbon.getSelected();
    if (selected == ribbon.reported) return;
    ribbon.reported = selected;
    ribbon.selectionChanged();
}

// Selects the tab wanted, kept within its tabs
void select(Ribbon& ribbon) {
    int last = (int)ribbon.tabs.size() - 1;
    if (last >= 0) ribbon.notebook->set_current_page(std::clamp(ribbon.wanted, 0, last));
    changed(ribbon);
}

// The tab wanted becomes the one selected, once its tabs are first put in, so a tab put in later where a tab past its
// last was wanted isn't selected
void settle(Ribbon& ribbon) {
    if (!ribbon.tabs.empty()) ribbon.wanted = ribbon.getSelected();
}

} // namespace

void Ribbon::createNative(Control* parent, size_t position) {
    (void)position;
    wanted = properties.SelectedTab - 1;
    notebook = Gtk::manage(new Gtk::Notebook());
    notebook->set_scrollable(true);
    if (properties.Width > 0 && properties.Height > 0) {
        notebook->set_size_request(properties.Width, properties.Height);
    }
    areaOf(*parent)->put(*notebook, properties.Left, properties.Top);
    notebook->show();

    // The user picked a tab. GTK also switches as pages are put in and taken out, which the ribbon handles itself,
    // its pages and tabs differing in count meanwhile.
    switched = notebook->signal_switch_page().connect([this](Gtk::Widget*, guint) {
        if (notebook->get_n_pages() != (int)tabs.size()) return;
        wanted = notebook->get_current_page();
        changed(*this);
    }, true);
    resizedConnection = notebook->signal_size_allocate().connect([this](Gtk::Allocation&) {
        int width = 0;
        int height = 0;
        getPageSize(width, height);
        if (width == pageWidth && height == pageHeight) return;
        pageWidth = width;
        pageHeight = height;
        resized();
    }, true);
}

void Ribbon::destroyNative() {
    switched.disconnect();
    resizedConnection.disconnect();
    delete notebook;
    tabs.clear();
}

void* Ribbon::getNativeHandle() const {
    return notebook->gobj();
}

void Ribbon::setBounds(int left, int top, int width, int height) {
    moveWidget(*notebook, left, top);
    if (width > 0 && height > 0) {
        notebook->set_size_request(width, height);
    }
}

void Ribbon::setSelected(int index) {
    wanted = index;
    select(*this);
    settle(*this);
}

int Ribbon::getSelected() const {
    return tabs.empty() ? -1 : notebook->get_current_page();
}

// The current page's allocation once it's laid out, and otherwise its Size below the tabs, the height GTK asks for
// with empty pages
void Ribbon::getPageSize(int& width, int& height) const {
    Gtk::Widget* page = tabs.empty() ? nullptr : notebook->get_nth_page(notebook->get_current_page());
    if (page && page->get_mapped()) {
        width = page->get_allocated_width();
        height = page->get_allocated_height();
        return;
    }
    int requestedWidth = -1;
    int requestedHeight = -1;
    notebook->get_size_request(requestedWidth, requestedHeight);
    int chrome = 0;
    int natural = 0;
    GtkWidget* widget = GTK_WIDGET(notebook->gobj());
    GTK_WIDGET_GET_CLASS(widget)->get_preferred_height(widget, &chrome, &natural);
    width = std::max(0, requestedWidth - 2);
    height = std::max(0, requestedHeight - chrome);
}

void insertTab(Ribbon& ribbon, size_t index, RibbonTab& tab) {
    index = std::min(index, ribbon.tabs.size());
    Gtk::Layout* page = tab.page;
    ribbon.notebook->insert_page(*page, tab.properties.Title, (int)index);
    page->show();
    ribbon.tabs.insert(ribbon.tabs.begin() + (std::ptrdiff_t)index, &tab);
    // The tab selected stays selected when one goes before it. While its tabs are first put in, the one wanted isn't
    // there yet.
    if ((int)index <= ribbon.wanted && ribbon.wanted < (int)ribbon.tabs.size() - 1) ++ribbon.wanted;
    select(ribbon);
}

void removeTab(Ribbon& ribbon, RibbonTab& tab) {
    auto found = std::find(ribbon.tabs.begin(), ribbon.tabs.end(), &tab);
    if (found == ribbon.tabs.end()) return;
    int index = (int)(found - ribbon.tabs.begin());
    ribbon.tabs.erase(found);
    if (index < ribbon.wanted) --ribbon.wanted;
    select(ribbon);
    settle(ribbon);
}

} // namespace Luwow::Gui
