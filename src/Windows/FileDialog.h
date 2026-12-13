#pragma once

#include "Descriptors.h"
#include <string>
#include <vector>

namespace Luwow::Gui {

class Window;

std::vector<std::string> showNativeFileDialog(const FileDialogDescriptor& descriptor, Window* parent);

} // namespace Luwow::Gui
