#include "Panel.h"
#include "Button.h"
#include "TextLabel.h"
#include "TextBox.h"
#include "TextArea.h"
#include "Dropdown.h"
#include "Checkbox.h"
#include "ListView.h"
#include "Canvas.h"
#include "SplitView.h"
#include "ProgressBar.h"
#include "Ribbon.h"
#include "Handle.h"

namespace Luwow::Gui::ControlNode {

const std::vector<Property<Panel>>& Panel::GetProperties() {
    static const std::vector<Property<Panel>> properties = withDefaultProperties<Panel>({
        stringProperty<Panel, &PanelDescriptor::Title>("Title", [](Panel& panel) {
            panel.native->setTitle(panel.properties.Title);
        }, false),
    });
    return properties;
}

bool Panel::holds(const Control& child) {
    return dynamic_cast<const Button*>(&child)
        || dynamic_cast<const TextLabel*>(&child)
        || dynamic_cast<const TextBox*>(&child)
        || dynamic_cast<const TextArea*>(&child)
        || dynamic_cast<const Dropdown*>(&child)
        || dynamic_cast<const Checkbox*>(&child)
        || dynamic_cast<const ListView*>(&child)
        || dynamic_cast<const Canvas*>(&child)
        || dynamic_cast<const Panel*>(&child)
        || dynamic_cast<const SplitView*>(&child)
        || dynamic_cast<const ProgressBar*>(&child)
        || dynamic_cast<const Ribbon*>(&child);
}

int Panel::getContentInset(lua_State* L, Panel& panel) {
    int inset[4] = {};
    if (panel.native && nativeHandle(panel)) panel.native->getContentInset(inset[0], inset[1], inset[2], inset[3]);
    lua_createtable(L, 0, 4);
    const char* const sides[] = { "Left", "Top", "Right", "Bottom" };
    for (int i = 0; i < 4; ++i) {
        lua_pushinteger(L, inset[i]);
        lua_setfield(L, -2, sides[i]);
    }
    return 1;
}

void Panel::pushHandle(lua_State* L) {
    Handle<Panel>::Push(L, shared_from_this());
}

void Panel::readProperties(lua_State* L, int index) {
    readDescriptor<Panel>(L, index, properties);
}

void Panel::createNative(lua_State* L, Control* parent, size_t position) {
    (void)L;
    native.reset(module->createPanel(properties, nativeControl(*parent)));
    if (auto* split = dynamic_cast<SplitView*>(parent)) split->native->insertPane(position, native.get());
}

void Panel::destroyNative() {
    IPanel* pane = native.get();
    native.reset();
    auto* split = dynamic_cast<SplitView*>(parent);
    if (pane && split && split->native) split->native->removePane(pane);
}

} // namespace Luwow::Gui::ControlNode
