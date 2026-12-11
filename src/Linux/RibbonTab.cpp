#include "Ribbon.h"

namespace Luwow::Gui {

// RibbonTab

void RibbonTab::createNative(Control* parent, size_t position) {
    ribbon = static_cast<Ribbon*>(parent);
    page = Gtk::manage(new Gtk::Layout());
    insertTab(*ribbon, position, *this);
}

// Its page leaves the notebook as it's deleted
void RibbonTab::destroyNative() {
    delete page;
    if (ribbon->created) removeTab(*ribbon, *this);
}

void* RibbonTab::getNativeHandle() const {
    return page->gobj();
}

void RibbonTab::setTitle(const std::string& title) {
    if (page->get_parent()) ribbon->notebook->set_tab_label_text(*page, title);
}

// RibbonGroup

// Its tab places it
void RibbonGroup::createNative(Control* parent, size_t position) {
    (void)position;
    frame.create(*parent, properties.Title, 0, 0, 0, 0);
}

void RibbonGroup::destroyNative() {
    frame.destroy();
}

void* RibbonGroup::getNativeHandle() const {
    return frame.getArea()->gobj();
}

void RibbonGroup::setBounds(int left, int top, int width, int height) {
    frame.setBounds(left, top, width, height);
}

void RibbonGroup::setTitle(const std::string& title) {
    frame.setTitle(title);
}

void RibbonGroup::getContentInset(int& left, int& top, int& right, int& bottom) const {
    frame.getContentInset(left, top, right, bottom);
}

} // namespace Luwow::Gui
