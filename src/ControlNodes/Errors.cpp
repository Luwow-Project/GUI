#include "Errors.h"
#include "Control.h"
#include "lualib.h"

#include <algorithm>
#include <cctype>
#include <cstdarg>
#include <cstdio>
#include <cstring>

namespace Luwow::Gui {

namespace {

const char* const TracebackHeader = "\nstack traceback:";

// Whether the message starts with a place in a script
bool hasPlace(const std::string& message) {
    size_t colon = message.find(':');
    if (colon == std::string::npos || colon == 0) return false;
    size_t digits = colon + 1;
    while (digits < message.size() && std::isdigit((unsigned char)message[digits])) ++digits;
    return digits > colon + 1 && digits < message.size() && message[digits] == ':';
}

// The level of the first frame of a script
int scriptLevel(lua_State* L) {
    lua_Debug frame = {};
    for (int level = 0; lua_getinfo(L, level, "s", &frame); ++level) {
        if (std::strcmp(frame.what, "C") != 0) return level;
    }
    return -1;
}

} // namespace

// Luau's own where and traceback, from the script's frame
void addErrorTrace(lua_State* L) {
    if (lua_type(L, -1) != LUA_TSTRING) return;
    std::string message = lua_tostring(L, -1);
    if (message.find(TracebackHeader) != std::string::npos) return;
    int level = scriptLevel(L);
    if (level < 0) return;

    if (!hasPlace(message)) {
        luaL_where(L, level);
        message = lua_tostring(L, -1) + message;
        lua_pop(L, 1);
    }
    luaL_traceback(L, L, nullptr, level);
    std::string frames = lua_tostring(L, -1);
    lua_pop(L, 1);
    while (!frames.empty() && frames.back() == '\n') frames.pop_back();
    message += TracebackHeader;
    message += "\n" + frames;
    lua_pop(L, 1);
    lua_pushlstring(L, message.data(), message.size());
}

void guiError(lua_State* L, const char* format, ...) {
    char buffer[1024];
    va_list args;
    va_start(args, format);
    std::vsnprintf(buffer, sizeof(buffer), format, args);
    va_end(args);
    lua_pushstring(L, buffer);
    addErrorTrace(L);
    lua_error(L);
}

std::string describeValue(lua_State* L, int index) {
    switch (lua_type(L, index)) {
        case LUA_TNIL:
            return "nil";
        case LUA_TBOOLEAN:
            return lua_toboolean(L, index) ? "true" : "false";
        case LUA_TNUMBER: {
            char number[64];
            std::snprintf(number, sizeof(number), "%.14g", lua_tonumber(L, index));
            return number;
        }
        case LUA_TSTRING: {
            size_t length = 0;
            const char* text = lua_tolstring(L, index, &length);
            std::string shown(text, std::min(length, (size_t)40));
            return "\"" + shown + (length > 40 ? "...\"" : "\"");
        }
    }
    if (std::shared_ptr<Control> control = controlArg(L, index)) return std::string("a ") + control->typeName();
    return std::string("a ") + luaL_typename(L, index);
}

DescriptorPath::DescriptorPath(std::string step) {
    steps().push_back(std::move(step));
}

DescriptorPath::~DescriptorPath() {
    steps().pop_back();
}

std::string DescriptorPath::suffix() {
    if (steps().size() < 2) return {};
    std::string path;
    for (const std::string& step : steps()) path += (path.empty() ? "" : ".") + step;
    return " (at " + path + ")";
}

bool DescriptorPath::empty() {
    return steps().empty();
}

std::vector<std::string>& DescriptorPath::steps() {
    static std::vector<std::string> steps;
    return steps;
}

} // namespace Luwow::Gui
