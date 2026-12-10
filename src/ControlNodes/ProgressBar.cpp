#include "ProgressBar.h"
#include "Handle.h"

namespace Luwow::Gui::ControlNode {

namespace {

Property<ProgressBar> valueProperty() {
    return {
        "Value", "a number from 0 to 1", false,
        [](lua_State* L, int index, ProgressBarDescriptor& descriptor) {
            if (lua_type(L, index) != LUA_TNUMBER) return false;
            double value = lua_tonumber(L, index);
            if (!(value >= 0 && value <= 1)) return false;
            descriptor.Value = value;
            return true;
        },
        [](lua_State* L, const ProgressBarDescriptor& descriptor) { lua_pushnumber(L, descriptor.Value); },
        [](const ProgressBarDescriptor& a, const ProgressBarDescriptor& b) { return a.Value == b.Value; },
        [](ProgressBar& bar) { bar.native->setValue(bar.properties.Value); },
    };
}

} // namespace

const std::vector<Property<ProgressBar>>& ProgressBar::GetProperties() {
    static const std::vector<Property<ProgressBar>> properties = withDefaultProperties<ProgressBar>({
        valueProperty(),
        boolProperty<ProgressBar, &ProgressBarDescriptor::Indeterminate>("Indeterminate", [](ProgressBar& bar) {
            bar.native->setIndeterminate(bar.properties.Indeterminate);
        }),
    });
    return properties;
}

void ProgressBar::pushHandle(lua_State* L) {
    Handle<ProgressBar>::Push(L, shared_from_this());
}

void ProgressBar::readProperties(lua_State* L, int index) {
    readDescriptor<ProgressBar>(L, index, properties);
}

void ProgressBar::createNative(lua_State* L, Control* parent, size_t position) {
    (void)L;
    (void)position;
    native.reset(module->createProgressBar(properties, nativeControl(*parent)));
}

} // namespace Luwow::Gui::ControlNode
