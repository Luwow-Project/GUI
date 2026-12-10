#pragma once

#include "Control.h"
#include "Property.h"

namespace Luwow::Gui::ControlNode {

// A bar in a window showing how much of some work is done
class ProgressBar : public Control {
public:
    static constexpr const char* TypeName = "ProgressBar";
    static const std::vector<Property<ProgressBar>>& GetProperties();

    using Control::Control;
    const char* typeName() const override { return TypeName; }
    void pushHandle(lua_State* L) override;
    const DefaultDescriptor* defaultDescriptor() const override { return &properties; }
    void readProperties(lua_State* L, int index) override;
    void createNative(lua_State* L, Control* parent, size_t position) override;
    void destroyNative() override { native.reset(); }

    ProgressBarDescriptor properties;
    std::unique_ptr<IProgressBar> native;
};

} // namespace Luwow::Gui::ControlNode
