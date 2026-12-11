#pragma once

#include "Control.h"
#include "Property.h"

namespace Luwow::Gui {

// A check box with its caption in a window
class Checkbox final : public Control, public NativeCheckbox {
public:
    static constexpr const char* TypeName = "Checkbox";
    static const std::vector<Property<Checkbox>>& GetProperties();

    const char* typeName() const override { return TypeName; }
    void pushHandle(lua_State* L) override;
    const DefaultDescriptor* defaultDescriptor() const override { return &properties; }
    void readProperties(lua_State* L, int index) override;
    void sync(lua_State* L) override;

    CheckboxDescriptor properties;

    // Its native control's, which the platform defines
    void createNative(Control* parent, size_t position) override;
    void destroyNative() override;
    void* getNativeHandle() const override;
    void setBounds(int left, int top, int width, int height) override;

    // The platform's
    void setCaption(const std::string& caption);
    void setChecked(bool checked);
    bool isChecked() const;

    // For the platform: the user toggled it
    void toggled() { syncFromNative(*this); }
};

} // namespace Luwow::Gui
