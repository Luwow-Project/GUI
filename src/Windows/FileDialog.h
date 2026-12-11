#pragma once

#include "Descriptors.h"
#include <string>
#include <vector>

namespace Luwow::Gui {

namespace ControlNode {
class Window;
}

std::vector<std::string> showNativeFileDialog(const FileDialogDescriptor& descriptor, ControlNode::Window* parent);

} // namespace Luwow::Gui
