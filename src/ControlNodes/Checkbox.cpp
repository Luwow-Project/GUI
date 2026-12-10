#include "Checkbox.h"
#include "Handle.h"
#include "Window.h"

namespace Luwow::Gui::ControlNode {

const std::vector<Property<Checkbox>>& Checkbox::GetProperties() {
    static const std::vector<Property<Checkbox>> properties = withDefaultTextProperties<Checkbox>({
        stringProperty<Checkbox, &CheckboxDescriptor::Caption>("Caption", [](Checkbox& checkbox) {
            checkbox.native->setCaption(checkbox.properties.Caption);
        }),
        boolProperty<Checkbox, &CheckboxDescriptor::Checked>("Checked", [](Checkbox& checkbox) {
            checkbox.native->setChecked(checkbox.properties.Checked);
        }),
    });
    return properties;
}

void Checkbox::pushHandle(lua_State* L) {
    Handle<Checkbox>::Push(L, shared_from_this());
}

void Checkbox::readProperties(lua_State* L, int index) {
    readDescriptor<Checkbox>(L, index, properties);
}

void Checkbox::createNative(lua_State* L, Control* parent, size_t position) {
    (void)L;
    (void)position;
    native.reset(module->createCheckbox(properties, nativeControl(*parent)));
    native->onCommand = syncHandler(*this);
}

void Checkbox::sync(lua_State* L) {
    CheckboxDescriptor before = properties;
    properties.Checked = native->isChecked();
    fireChanges(L, *this, before);
}

} // namespace Luwow::Gui::ControlNode
