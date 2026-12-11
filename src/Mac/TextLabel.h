#pragma once

#include "ControlNodes/TextLabel.h"

namespace Luwow::Gui {

class TextLabel final : public ControlNode::TextLabel {
public:
    void createNative(Control* parent, size_t position) override;
    void destroyNative() override;
    void* getNativeHandle() const override { return nativeLabel; }
    void setBounds(int left, int top, int width, int height) override;

private:
    void setText(const std::string& text) override;

    void* nativeLabel = nullptr;
};

} // namespace Luwow::Gui
