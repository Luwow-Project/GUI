#pragma once

#include "Control.h"
#include "Property.h"

namespace Luwow::Gui {

// A push button in a window
class Button final : public Control, public NativeButton {
public:
    static constexpr const char* TypeName = "Button";
    static const std::vector<Property<Button>>& GetProperties();

    const char* typeName() const override { return TypeName; }
    void pushHandle(lua_State* L) override;
    std::vector<const char*> events() const override { return { "OnPressed" }; }
    const DefaultDescriptor* defaultDescriptor() const override { return &properties; }
    void readProperties(lua_State* L, int index) override;

    ButtonDescriptor properties;

    // Its native control's, which the platform defines
    void createNative(Control* parent, size_t position) override;
    void destroyNative() override;
    void* getNativeHandle() const override;
    void setBounds(int left, int top, int width, int height) override;

    // The platform's
    void setCaption(const std::string& caption);

    // For the platform: the user pressed it
    void pressed() { fireFromNative(*this, "OnPressed"); }
};

} // namespace Luwow::Gui
