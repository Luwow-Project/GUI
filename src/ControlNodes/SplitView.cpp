#include "SplitView.h"
#include "Panel.h"
#include "Handle.h"

#include <cstring>

namespace Luwow::Gui::ControlNode {

namespace {

// "Horizontal", side by side, or "Vertical", one above the other
Property<SplitView> orientationProperty() {
    return {
        "Orientation", "\"Horizontal\" or \"Vertical\"", false,
        [](lua_State* L, int index, SplitViewDescriptor& descriptor) {
            if (!lua_isstring(L, index)) return false;
            const char* value = lua_tostring(L, index);
            bool vertical = std::strcmp(value, "Vertical") == 0;
            if (!vertical && std::strcmp(value, "Horizontal") != 0) return false;
            descriptor.Vertical = vertical;
            return true;
        },
        [](lua_State* L, const SplitViewDescriptor& descriptor) {
            lua_pushstring(L, descriptor.Vertical ? "Vertical" : "Horizontal");
        },
        [](const SplitViewDescriptor& a, const SplitViewDescriptor& b) { return a.Vertical == b.Vertical; },
        [](SplitView& split) { split.native->setVertical(split.properties.Vertical); },
    };
}

} // namespace

const std::vector<Property<SplitView>>& SplitView::GetProperties() {
    static const std::vector<Property<SplitView>> properties = withDefaultProperties<SplitView>({
        orientationProperty(),
        countProperty<SplitView, &SplitViewDescriptor::DividerPosition>("DividerPosition", [](SplitView& split) {
            split.native->setPosition(split.properties.DividerPosition);
        }),
        pairProperty<SplitView, &SplitViewDescriptor::MinimumFirst, &SplitViewDescriptor::MinimumSecond>("MinimumPaneSizes", [](SplitView& split) {
            split.native->setMinimums(split.properties.MinimumFirst, split.properties.MinimumSecond);
        }),
    });
    return properties;
}

bool SplitView::acceptsChild(const Control& child) const {
    return dynamic_cast<const Panel*>(&child) != nullptr;
}

std::string SplitView::refuseChild(const Control& child) const {
    std::string refused = Control::refuseChild(child);
    if (refused.empty() && children.size() >= 2) return "a SplitView has only two Panels";
    return refused;
}

void SplitView::pushHandle(lua_State* L) {
    Handle<SplitView>::Push(L, shared_from_this());
}

void SplitView::readProperties(lua_State* L, int index) {
    readDescriptor<SplitView>(L, index, properties);
}

void SplitView::createNative(lua_State* L, Control* parent, size_t position) {
    (void)L;
    (void)position;
    native.reset(module->createSplitView(properties, nativeControl(*parent)));
    native->onPositionChanged = syncHandler(*this);
}

void SplitView::sync(lua_State* L) {
    SplitViewDescriptor before = properties;
    properties.DividerPosition = native->getPosition();
    fireChanges(L, *this, before);
}

} // namespace Luwow::Gui::ControlNode
