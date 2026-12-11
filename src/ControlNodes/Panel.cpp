#include "Panel.h"
#include "Button.h"
#include "TextLabel.h"
#include "TextBox.h"
#include "TextArea.h"
#include "Dropdown.h"
#include "Checkbox.h"
#include "ListView.h"
#include "SplitView.h"
#include "ProgressBar.h"
#include "Ribbon.h"
#include "Handle.h"

namespace Luwow::Gui::ControlNode {

const std::vector<Property<Panel>>& Panel::GetProperties() {
    static const std::vector<Property<Panel>> properties = withDefaultProperties<Panel>({
        stringProperty<Panel, &PanelDescriptor::Title>("Title", [](Panel& panel) {
            panel.setTitle(panel.properties.Title);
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
        || dynamic_cast<const Panel*>(&child)
        || dynamic_cast<const SplitView*>(&child)
        || dynamic_cast<const ProgressBar*>(&child)
        || dynamic_cast<const Ribbon*>(&child);
}

int Panel::getContentInsetMethod(lua_State* L, Panel& panel) {
    int inset[4] = {};
    if (nativeHandle(panel)) panel.getContentInset(inset[0], inset[1], inset[2], inset[3]);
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

} // namespace Luwow::Gui::ControlNode
