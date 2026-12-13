#pragma once

#include "Control.h"
#include "Property.h"

namespace Luwow::Gui {

// A single-line text field in a window
class TextBox final : public Control, public NativeTextBox {
public:
    static constexpr const char* TypeName = "TextBox";
    static const std::vector<Property<TextBox>>& GetProperties();

    const char* typeName() const override { return TypeName; }
    void pushHandle(lua_State* L) override;
    std::vector<const char*> events() const override { return { "OnCommitted" }; }
    const DefaultDescriptor* defaultDescriptor() const override { return &properties; }
    void readProperties(lua_State* L, int index) override;
    void sync(lua_State* L) override;

    TextBoxDescriptor properties;

    // Its native control's, which the platform defines
    void createNative(Control* parent, size_t position) override;
    void destroyNative() override;
    void* getNativeHandle() const override;
    void setBounds(int left, int top, int width, int height) override;

    // The platform's
    void setText(const std::string& text);
    std::string getText() const;

    // For the platform
    // The user changed the text
    void textChanged() { syncFromNative(*this); }
    // The user pressed Enter in it, or it lost the focus. What it runs may take the text box away.
    void committed(bool enter);
};

} // namespace Luwow::Gui
