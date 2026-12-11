#pragma once

#include "ControlNodes/TextBox.h"

namespace Luwow::Gui {

class TextBox final : public ControlNode::TextBox {
public:
    void createNative(Control* parent, size_t position) override;
    void destroyNative() override;
    void* getNativeHandle() const override { return nativeField; }
    void setBounds(int left, int top, int width, int height) override;

    // From its delegate: the text changed, which runs textChanged when the user changed it
    void textDidChange();
    // From its delegate, as the user presses Enter in it or it loses the focus
    using ControlNode::TextBox::committed;

private:
    void setText(const std::string& text) override;
    std::string getText() const override;

    void* nativeField = nullptr;
    void* nativeDelegate = nullptr;
    bool updating = false;
};

} // namespace Luwow::Gui
