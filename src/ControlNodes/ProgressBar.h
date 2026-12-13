#pragma once

#include "Control.h"
#include "Property.h"

namespace Luwow::Gui {

// A bar in a window showing how much of some work is done
class ProgressBar final : public Control, public NativeProgressBar {
public:
    static constexpr const char* TypeName = "ProgressBar";
    static const std::vector<Property<ProgressBar>>& GetProperties();

    const char* typeName() const override { return TypeName; }
    void pushHandle(lua_State* L) override;
    const DefaultDescriptor* defaultDescriptor() const override { return &properties; }
    void readProperties(lua_State* L, int index) override;

    ProgressBarDescriptor properties;

    // Its native control's, which the platform defines
    void createNative(Control* parent, size_t position) override;
    void destroyNative() override;
    void* getNativeHandle() const override;
    void setBounds(int left, int top, int width, int height) override;

    // The platform's. The value is from 0 to 1.
    void setValue(double value);
    void setIndeterminate(bool indeterminate);
};

} // namespace Luwow::Gui
