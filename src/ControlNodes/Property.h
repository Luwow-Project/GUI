#pragma once

#include "Control.h"
#include "Descriptors.h"
#include "Errors.h"
#include "lua.h"
#include "lualib.h"

#include <cmath>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

namespace Luwow::Gui {

// A property of the ControlNode N, kept in a field of its descriptor. N's list of them is all there
// is to its properties: reading its descriptor, and the handle's getters and setters.
template <typename N>
struct Property {
    using Descriptor = std::remove_cvref_t<decltype(std::declval<N&>().properties)>;

    const char* name;
    // What the value must be, for errors
    const char* expected;
    // Whether a descriptor must have it
    bool required;
    // Reads the value at index into the descriptor, false when it isn't the property's type
    bool (*read)(lua_State* L, int index, Descriptor& descriptor);
    void (*push)(lua_State* L, const Descriptor& descriptor);
    bool (*same)(const Descriptor& a, const Descriptor& b);
    // Gives the control's native control the value set
    void (*apply)(N& control);
};

template <typename N>
using Properties = std::vector<Property<N>>;

// A string property
template <typename N, auto Field>
Property<N> stringProperty(const char* name, void (*apply)(N&), bool required = true) {
    using D = typename Property<N>::Descriptor;
    return {
        name, "a string", required,
        [](lua_State* L, int index, D& descriptor) {
            if (!lua_isstring(L, index)) return false;
            descriptor.*Field = lua_tostring(L, index);
            return true;
        },
        [](lua_State* L, const D& descriptor) {
            const std::string& value = descriptor.*Field;
            lua_pushlstring(L, value.data(), value.size());
        },
        [](const D& a, const D& b) { return a.*Field == b.*Field; },
        apply,
    };
}

// An optional boolean property
template <typename N, auto Field>
Property<N> boolProperty(const char* name, void (*apply)(N&)) {
    using D = typename Property<N>::Descriptor;
    return {
        name, "a boolean", false,
        [](lua_State* L, int index, D& descriptor) {
            if (!lua_isboolean(L, index)) return false;
            descriptor.*Field = lua_toboolean(L, index) != 0;
            return true;
        },
        [](lua_State* L, const D& descriptor) { lua_pushboolean(L, descriptor.*Field); },
        [](const D& a, const D& b) { return a.*Field == b.*Field; },
        apply,
    };
}

// An optional number of pixels, 0 or more, rounded to the nearest whole pixel as Size and Position are
template <typename N, auto Field>
Property<N> countProperty(const char* name, void (*apply)(N&)) {
    using D = typename Property<N>::Descriptor;
    return {
        name, "a number, 0 or more", false,
        [](lua_State* L, int index, D& descriptor) {
            if (lua_type(L, index) != LUA_TNUMBER) return false;
            double value = lua_tonumber(L, index);
            if (!(value >= 0) || value > 1e9) return false;
            descriptor.*Field = (int)std::lround(value);
            return true;
        },
        [](lua_State* L, const D& descriptor) { lua_pushinteger(L, descriptor.*Field); },
        [](const D& a, const D& b) { return a.*Field == b.*Field; },
        apply,
    };
}

// An optional {x, y} or {width, height}, a new table each time it's read
template <typename N, auto First, auto Second>
Property<N> pairProperty(const char* name, void (*apply)(N&)) {
    using D = typename Property<N>::Descriptor;
    return {
        name, "a table of two numbers", false,
        [](lua_State* L, int index, D& descriptor) {
            return readPair(L, index, descriptor.*First, descriptor.*Second);
        },
        [](lua_State* L, const D& descriptor) { pushPair(L, descriptor.*First, descriptor.*Second); },
        [](const D& a, const D& b) { return a.*First == b.*First && a.*Second == b.*Second; },
        apply,
    };
}

// The property, made one scripts only read and descriptors don't have
template <typename N>
Property<N> readOnly(Property<N> property) {
    property.read = nullptr;
    property.apply = nullptr;
    return property;
}

// N's own properties followed by those of every control in a window: Size, Position, Visible and Enabled
template <typename N>
Properties<N> withDefaultProperties(Properties<N> properties) {
    auto applyBounds = [](N& control) {
        const DefaultDescriptor& p = control.properties;
        control.native->setBounds(p.Left, p.Top, p.Width, p.Height);
    };
    properties.push_back(pairProperty<N, &DefaultDescriptor::Width, &DefaultDescriptor::Height>("Size", applyBounds));
    properties.push_back(pairProperty<N, &DefaultDescriptor::Left, &DefaultDescriptor::Top>("Position", applyBounds));
    properties.push_back(boolProperty<N, &DefaultDescriptor::Visible>("Visible", [](N& control) {
        setNativeVisible(control.native->getNativeHandle(), control.properties.Visible);
    }));
    properties.push_back(boolProperty<N, &DefaultDescriptor::Enabled>("Enabled", [](N& control) {
        setNativeEnabled(control.native->getNativeHandle(), control.properties.Enabled);
    }));
    return properties;
}

// N's own properties followed by those of every control in a window, and TextSize for a control with text
template <typename N>
Properties<N> withDefaultTextProperties(Properties<N> properties) {
    properties.push_back(countProperty<N, &DefaultDescriptor::TextSize>("TextSize", [](N& control) {
        setNativeTextSize(control.native->getNativeHandle(), control.properties.TextSize);
    }));
    return withDefaultProperties<N>(std::move(properties));
}

// Reads N's properties from the descriptor table at index
template <typename N>
void readDescriptor(lua_State* L, int index, typename Property<N>::Descriptor& descriptor) {
    for (const Property<N>& property : N::GetProperties()) {
        if (!property.read) continue;
        lua_getfield(L, index, property.name);
        if (lua_isnil(L, -1)) {
            if (property.required) {
                luaL_error(L, "%s descriptor needs %s, %s%s", N::TypeName, property.name, property.expected, DescriptorPath::suffix().c_str());
            }
        } else if (!property.read(L, -1, descriptor)) {
            luaL_error(L, "%s descriptor's %s must be %s, got %s%s", N::TypeName, property.name, property.expected,
                describeValue(L, -1).c_str(), DescriptorPath::suffix().c_str());
        }
        lua_pop(L, 1);
    }
}

// Fires the Changed signal of each of the control's properties that's no longer what it was before
template <typename N>
void fireChanges(lua_State* L, N& control, const typename Property<N>::Descriptor& before) {
    if (control.applying) return;
    for (const Property<N>& property : N::GetProperties()) {
        if (property.same(before, control.properties)) continue;
        property.push(L, control.properties);
        fireSignal(L, control, std::string("Changed:") + property.name, 1);
    }
}

} // namespace Luwow::Gui
