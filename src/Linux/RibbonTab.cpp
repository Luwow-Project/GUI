#include "RibbonTab.h"
#include "Ribbon.h"

#include <stdexcept>

namespace Luwow::Gui {

RibbonTab::RibbonTab(const RibbonTabDescriptor& descriptor, IControl* parent) : title(descriptor.Title) {
    ribbon = dynamic_cast<Ribbon*>(parent);
    if (!ribbon) throw std::runtime_error("A ribbon tab's parent must be a Ribbon");
    window = ribbon->getWindow();
    page = Gtk::manage(new Gtk::Layout());
}

// Its page leaves the notebook as it's deleted
RibbonTab::~RibbonTab() {
    delete page;
}

void RibbonTab::setTitle(const std::string& title) {
    this->title = title;
    if (page->get_parent()) ribbon->getNotebook()->set_tab_label_text(*page, title);
}

} // namespace Luwow::Gui
