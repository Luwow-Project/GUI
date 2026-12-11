#pragma once

#include "Control.h"
#include "Property.h"

namespace Luwow::Gui::ControlNode {

// A bar in a window showing how much of some work is done
class ProgressBar : public Control {
public:
    static constexpr const char* TypeName = "ProgressBar";
    static const std::vector<Property<ProgressBar>>& GetProperties();
    // Made by the platform, as its kind of ProgressBar
    static std::shared_ptr<ProgressBar> create();

    const char* typeName() const override { return TypeName; }
    void pushHandle(lua_State* L) override;
    const DefaultDescriptor* defaultDescriptor() const override { return &properties; }
    void readProperties(lua_State* L, int index) override;

    ProgressBarDescriptor properties;

protected:
    // The platform's. The value is from 0 to 1.
    virtual void setValue(double value) = 0;
    virtual void setIndeterminate(bool indeterminate) = 0;
};

} // namespace Luwow::Gui::ControlNode
