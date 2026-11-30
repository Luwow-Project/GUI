#include "Ribbon.h"
#include "Button.h"
#include "TextLabel.h"
#include "TextBox.h"
#include "Dropdown.h"
#include "Checkbox.h"
#include "ProgressBar.h"
#include "Handle.h"

#include <algorithm>

namespace Luwow::Gui::ControlNode {

namespace {

// Between groups, between a group's controls, and around them, in pixels
constexpr int Gap = 4;
// A group with no controls, which still shows its title
constexpr int EmptyGroupWidth = 60;

} // namespace

// Ribbon

const Properties<Ribbon>& Ribbon::GetProperties() {
    static const Properties<Ribbon> properties = withDefaultProperties<Ribbon>({
        countProperty<Ribbon, &RibbonDescriptor::SelectedTab>("SelectedTab", [](Ribbon& ribbon) {
            ribbon.native->setSelected(ribbon.properties.SelectedTab - 1);
        }),
    });
    return properties;
}

bool Ribbon::acceptsChild(const Control& child) const {
    return dynamic_cast<const RibbonTab*>(&child) != nullptr;
}

void Ribbon::pushHandle(lua_State* L) {
    Handle<Ribbon>::Push(L, shared_from_this());
}

void Ribbon::readProperties(lua_State* L, int index) {
    readDescriptor<Ribbon>(L, index, properties);
}

void Ribbon::createNative(lua_State* L, Control* parent, size_t position) {
    (void)L;
    (void)position;
    native.reset(module->createRibbon(properties, nativeControl(*parent)));
    native->onSelectionChanged = syncHandler(*this);
    std::weak_ptr<Control> weak = shared_from_this();
    native->onResized = [weak] {
        std::shared_ptr<Control> ribbon = weak.lock();
        if (ribbon && ribbon->alive) ribbon->childrenChanged();
    };
}

// Its tab is the one selected, which putting tabs in and taking them out changes
void Ribbon::sync(lua_State* L) {
    RibbonDescriptor before = properties;
    properties.SelectedTab = native->getSelected() + 1;
    fireChanges(L, *this, before);
}

void Ribbon::childrenChanged() {
    for (const std::shared_ptr<Control>& tab : children) static_cast<RibbonTab&>(*tab).layout();
}

// RibbonTab

const Properties<RibbonTab>& RibbonTab::GetProperties() {
    static const Properties<RibbonTab> properties = {
        stringProperty<RibbonTab, &RibbonTabDescriptor::Title>("Title", [](RibbonTab& tab) {
            tab.native->setTitle(tab.properties.Title);
        }, false),
    };
    return properties;
}

bool RibbonTab::acceptsChild(const Control& child) const {
    return dynamic_cast<const RibbonGroup*>(&child) != nullptr;
}

void RibbonTab::pushHandle(lua_State* L) {
    Handle<RibbonTab>::Push(L, shared_from_this());
}

void RibbonTab::readProperties(lua_State* L, int index) {
    readDescriptor<RibbonTab>(L, index, properties);
}

void RibbonTab::createNative(lua_State* L, Control* parent, size_t position) {
    (void)L;
    auto& ribbon = static_cast<Ribbon&>(*parent);
    native.reset(module->createRibbonTab(properties, ribbon.native.get()));
    ribbon.native->insertTab(position, native.get());
}

void RibbonTab::destroyNative() {
    IRibbonTab* tab = native.get();
    native.reset();
    auto* ribbon = dynamic_cast<Ribbon*>(parent);
    if (tab && ribbon && ribbon->native) ribbon->native->removeTab(tab);
}

void RibbonTab::layout() {
    auto* ribbon = dynamic_cast<Ribbon*>(parent);
    if (!native || !ribbon || !ribbon->native) return;
    int pageWidth = 0;
    int pageHeight = 0;
    ribbon->native->getPageSize(pageWidth, pageHeight);
    int left = Gap;
    for (const std::shared_ptr<Control>& child : children) {
        auto& group = static_cast<RibbonGroup&>(*child);
        if (!group.native) continue;
        int width = group.arrange();
        group.native->setBounds(left, Gap, width, std::max(0, pageHeight - Gap * 2));
        left += width + Gap;
    }
}

// RibbonGroup

const Properties<RibbonGroup>& RibbonGroup::GetProperties() {
    static const Properties<RibbonGroup> properties = {
        stringProperty<RibbonGroup, &RibbonGroupDescriptor::Title>("Title", [](RibbonGroup& group) {
            group.native->setTitle(group.properties.Title);
        }, false),
    };
    return properties;
}

bool RibbonGroup::holds(const Control& child) {
    return dynamic_cast<const Button*>(&child)
        || dynamic_cast<const TextLabel*>(&child)
        || dynamic_cast<const TextBox*>(&child)
        || dynamic_cast<const Dropdown*>(&child)
        || dynamic_cast<const Checkbox*>(&child)
        || dynamic_cast<const ProgressBar*>(&child);
}

void RibbonGroup::pushHandle(lua_State* L) {
    Handle<RibbonGroup>::Push(L, shared_from_this());
}

void RibbonGroup::readProperties(lua_State* L, int index) {
    readDescriptor<RibbonGroup>(L, index, properties);
}

// A native panel, its frame and title the group's
void RibbonGroup::createNative(lua_State* L, Control* parent, size_t position) {
    (void)L;
    (void)position;
    PanelDescriptor panel;
    panel.Title = properties.Title;
    native.reset(module->createPanel(panel, nativeControl(*parent)));
}

void RibbonGroup::childrenChanged() {
    if (auto* tab = dynamic_cast<RibbonTab*>(parent)) tab->layout();
}

int RibbonGroup::arrange() {
    int inset[4] = {};
    native->getContentInset(inset[0], inset[1], inset[2], inset[3]);
    int left = inset[0] + Gap;
    bool placed = false;
    for (const std::shared_ptr<Control>& child : children) {
        const DefaultDescriptor* state = child->defaultDescriptor();
        void* handle = nativeHandle(*child);
        if (!state || !handle || !state->Visible) continue;
        int width = state->Width;
        int height = state->Height;
        if (width <= 0 || height <= 0) getNativeSize(handle, width, height);
        setNativeBounds(handle, left, inset[1] + Gap, width, height);
        left += width + Gap;
        placed = true;
    }
    return placed ? left + inset[2] : EmptyGroupWidth;
}

} // namespace Luwow::Gui::ControlNode
