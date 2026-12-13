#pragma once

#include "Control.h"
#include "Property.h"

namespace Luwow::Gui {

// A static text label in a window
class TextLabel final : public Control, public NativeTextLabel {
public:
    static constexpr const char* TypeName = "TextLabel";
    static const std::vector<Property<TextLabel>>& GetProperties();

    const char* typeName() const override { return TypeName; }
    void pushHandle(lua_State* L) override;
    const DefaultDescriptor* defaultDescriptor() const override { return &properties; }
    void readProperties(lua_State* L, int index) override;

    TextLabelDescriptor properties;

    // Its native control's, which the platform defines
    void createNative(Control* parent, size_t position) override;
    void destroyNative() override;
    void* getNativeHandle() const override;
    void setBounds(int left, int top, int width, int height) override;

    // The platform's
    void setText(const std::string& text);
};

} // namespace Luwow::Gui
