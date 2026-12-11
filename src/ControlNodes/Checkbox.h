#pragma once

#include "Control.h"
#include "Property.h"

namespace Luwow::Gui::ControlNode {

// A check box with its caption in a window
class Checkbox : public Control {
public:
    static constexpr const char* TypeName = "Checkbox";
    static const std::vector<Property<Checkbox>>& GetProperties();
    // Made by the platform, as its kind of Checkbox
    static std::shared_ptr<Checkbox> create();

    const char* typeName() const override { return TypeName; }
    void pushHandle(lua_State* L) override;
    const DefaultDescriptor* defaultDescriptor() const override { return &properties; }
    void readProperties(lua_State* L, int index) override;
    void sync(lua_State* L) override;

    CheckboxDescriptor properties;

protected:
    // The platform's
    virtual void setCaption(const std::string& caption) = 0;
    virtual void setChecked(bool checked) = 0;
    virtual bool isChecked() const = 0;

    // For the platform: the user toggled it
    void toggled() { syncFromNative(*this); }
};

} // namespace Luwow::Gui::ControlNode
