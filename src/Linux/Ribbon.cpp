#include "Ribbon.h"
#include "RibbonTab.h"
#include "Window.h"

#include <algorithm>

namespace Luwow::Gui {

Ribbon::Ribbon(const RibbonDescriptor& descriptor, IControl* parent) : wanted(descriptor.SelectedTab - 1) {
    window = windowOf(parent);

    notebook = Gtk::manage(new Gtk::Notebook());
    notebook->set_scrollable(true);
    if (descriptor.Width > 0 && descriptor.Height > 0) {
        notebook->set_size_request(descriptor.Width, descriptor.Height);
    }
    areaOf(parent)->put(*notebook, descriptor.Left, descriptor.Top);
    notebook->show();

    // The user picked a tab. GTK also switches as pages are put in and taken out, which the ribbon handles itself,
    // its pages and tabs differing in count meanwhile.
    switched = notebook->signal_switch_page().connect([this](Gtk::Widget*, guint) {
        if (notebook->get_n_pages() != (int)tabs.size()) return;
        wanted = notebook->get_current_page();
        changed();
    }, true);
    resized = notebook->signal_size_allocate().connect([this](Gtk::Allocation&) {
        int width = 0;
        int height = 0;
        getPageSize(width, height);
        if (width == pageWidth && height == pageHeight) return;
        pageWidth = width;
        pageHeight = height;
        std::function<void()> handler = onResized;
        if (handler) handler();
    }, true);
}

Ribbon::~Ribbon() {
    switched.disconnect();
    resized.disconnect();
    delete notebook;
}

void Ribbon::setBounds(int left, int top, int width, int height) {
    moveWidget(*notebook, left, top);
    if (width > 0 && height > 0) {
        notebook->set_size_request(width, height);
    }
}

void Ribbon::insertTab(size_t index, IRibbonTab* tab) {
    index = std::min(index, tabs.size());
    auto* ribbonTab = static_cast<RibbonTab*>(tab);
    Gtk::Layout* page = ribbonTab->getPage();
    notebook->insert_page(*page, ribbonTab->getTitle(), (int)index);
    page->show();
    tabs.insert(tabs.begin() + (std::ptrdiff_t)index, tab);
    // The tab selected stays selected when one goes before it. While its tabs are first put in, the one wanted isn't
    // there yet.
    if ((int)index <= wanted && wanted < (int)tabs.size() - 1) ++wanted;
    select();
}

void Ribbon::removeTab(IRibbonTab* tab) {
    auto found = std::find(tabs.begin(), tabs.end(), tab);
    if (found == tabs.end()) return;
    int index = (int)(found - tabs.begin());
    tabs.erase(found);
    if (index < wanted) --wanted;
    select();
    settle();
}

void Ribbon::setSelected(int index) {
    wanted = index;
    select();
    settle();
}

void Ribbon::settle() {
    if (!tabs.empty()) wanted = getSelected();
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

void Ribbon::select() {
    if (!tabs.empty()) notebook->set_current_page(std::clamp(wanted, 0, (int)tabs.size() - 1));
    changed();
}

void Ribbon::changed() {
    int selected = getSelected();
    if (selected == reported) return;
    reported = selected;
    std::function<void()> handler = onSelectionChanged;
    if (handler) handler();
}

} // namespace Luwow::Gui
