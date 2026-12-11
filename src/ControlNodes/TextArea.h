#pragma once

#include "Control.h"
#include "Property.h"

namespace Luwow::Gui {

// A multi-line text field in a window
class TextArea final : public Control, public NativeTextArea {
public:
    static constexpr const char* TypeName = "TextArea";
    static const std::vector<Property<TextArea>>& GetProperties();

    const char* typeName() const override { return TypeName; }
    void pushHandle(lua_State* L) override;
    const DefaultDescriptor* defaultDescriptor() const override { return &properties; }
    void readProperties(lua_State* L, int index) override;
    void sync(lua_State* L) override;

    TextAreaDescriptor properties;

    // Its native control's, which the platform defines
    void createNative(Control* parent, size_t position) override;
    void destroyNative() override;
    void* getNativeHandle() const override;
    void setBounds(int left, int top, int width, int height) override;

    // The platform's
    void setText(const std::string& text);
    std::string getText() const;

    // For the platform: the user changed the text
    void textChanged() { syncFromNative(*this); }
};

} // namespace Luwow::Gui
