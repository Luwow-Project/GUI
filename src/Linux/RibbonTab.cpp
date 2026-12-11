#include "RibbonTab.h"
#include "Ribbon.h"

namespace Luwow::Gui {

// RibbonTab

std::shared_ptr<ControlNode::RibbonTab> ControlNode::RibbonTab::create() {
    return std::make_shared<Gui::RibbonTab>();
}

void RibbonTab::createNative(Control* parent, size_t position) {
    ribbon = static_cast<Ribbon*>(parent);
    page = Gtk::manage(new Gtk::Layout());
    ribbon->insertTab(position, *this);
}

// Its page leaves the notebook as it's deleted
void RibbonTab::destroyNative() {
    delete page;
    if (ribbon->created) ribbon->removeTab(*this);
}

void RibbonTab::setTitle(const std::string& title) {
    if (page->get_parent()) ribbon->getNotebook()->set_tab_label_text(*page, title);
}

// RibbonGroup

std::shared_ptr<ControlNode::RibbonGroup> ControlNode::RibbonGroup::create() {
    return std::make_shared<Gui::RibbonGroup>();
}

// Its tab places it
void RibbonGroup::createNative(Control* parent, size_t position) {
    (void)position;
    frame.create(*parent, properties.Title, 0, 0, 0, 0);
}

} // namespace Luwow::Gui
