#pragma once

#include "ControlNodes/TextArea.h"

namespace Luwow::Gui {

class TextArea final : public ControlNode::TextArea {
public:
    void createNative(Control* parent, size_t position) override;
    void destroyNative() override;
    void* getNativeHandle() const override { return nativeTextView; }
    void setBounds(int left, int top, int width, int height) override;

    // From its observer: the text changed, which runs textChanged when the user changed it
    void textDidChange();

private:
    void setText(const std::string& text) override;
    std::string getText() const override;

    void* nativeScroll = nullptr;
    void* nativeTextView = nullptr;
    void* nativeObserver = nullptr;
    bool updating = false;
};

} // namespace Luwow::Gui
