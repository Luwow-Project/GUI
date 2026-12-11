#pragma once

#include "ControlNodes/TextLabel.h"

#include <gtkmm/label.h>

namespace Luwow::Gui {

class TextLabel final : public ControlNode::TextLabel {
public:
    void createNative(Control* parent, size_t position) override;
    void destroyNative() override;
    void* getNativeHandle() const override { return label->gobj(); }
    void setBounds(int left, int top, int width, int height) override;

private:
    void setText(const std::string& text) override;

    Gtk::Label* label = nullptr;
};

} // namespace Luwow::Gui
