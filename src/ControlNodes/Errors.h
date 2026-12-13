#pragma once

#include "lua.h"

#include <string>
#include <vector>

namespace Luwow::Gui {

// Gives the error message on top of the stack where in the script it was raised, before it, and the script's stack
// traceback, after it. A message that has its traceback already, or isn't a string, is left as it is.
void addErrorTrace(lua_State* L);

// Raises the formatted message as an error, with where in the script it was raised and the script's stack traceback
[[noreturn]] void guiError(lua_State* L, const char* format, ...);

// The value at index as an error shows it
std::string describeValue(lua_State* L, int index);

// Where the descriptor being read is in the one given to gui
class DescriptorPath {
public:
    explicit DescriptorPath(std::string step);
    ~DescriptorPath();
    DescriptorPath(const DescriptorPath&) = delete;
    DescriptorPath& operator=(const DescriptorPath&) = delete;

    // " (at Window.Children[2])" for a descriptor in another's Children, empty for the one given
    static std::string suffix();
    // Whether no descriptor is being read
    static bool empty();

private:
    static std::vector<std::string>& steps();
};

} // namespace Luwow::Gui
