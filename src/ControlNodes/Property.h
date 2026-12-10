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

// A property of ControlNode N.
template <typename N>
struct Property {
    using Descriptor = decltype(std::declval<N&>().properties);
    // The name of the property
    const char* name;
    // What the value must be, for errors
    const char* expected;
    // Whether a descriptor must have it
    bool required;
    // Sets the value at index into the descriptor, false when it isn't the property's type
    bool (*set)(lua_State* L, int index, Descriptor& descriptor);
    // Pushes a new value from the given descriptor to the stack
    void (*push)(lua_State* L, const Descriptor& descriptor);
    // Checks whether or not two descriptors are equal
    bool (*equal)(const Descriptor& a, const Descriptor& b);
    // Gives the control's native control the value set
    void (*apply)(N& control);
};

// A string property
template <typename N, auto Field>
Property<N> stringProperty(const char* name, void (*apply)(N&), bool required = true) {
    using Descriptor = typename Property<N>::Descriptor;
    return {
        name,
        "a string", 
        required,
        [](lua_State* L, int index, Descriptor& descriptor) {
            if (!lua_isstring(L, index)) return false;
            descriptor.*Field = lua_tostring(L, index);
            return true;
        },
        [](lua_State* L, const Descriptor& descriptor) {
            const std::string& value = descriptor.*Field;
            lua_pushlstring(L, value.data(), value.size());
        },
        [](const Descriptor& a, const Descriptor& b) { return a.*Field == b.*Field; },
        apply
    };
}

// An optional boolean property
template <typename N, auto Field>
Property<N> boolProperty(const char* name, void (*apply)(N&)) {
    using Descriptor = typename Property<N>::Descriptor;
    return {
        name, 
        "a boolean", 
        false,
        [](lua_State* L, int index, Descriptor& descriptor) {
            if (!lua_isboolean(L, index)) return false;
            descriptor.*Field = lua_toboolean(L, index) != 0;
            return true;
        },
        [](lua_State* L, const Descriptor& descriptor) { lua_pushboolean(L, descriptor.*Field); },
        [](const Descriptor& a, const Descriptor& b) { return a.*Field == b.*Field; },
        apply
    };
}

// An optional number of pixels, 0 or more, rounded to the nearest whole pixel
template <typename N, auto Field>
Property<N> countProperty(const char* name, void (*apply)(N&)) {
    using Descriptor = typename Property<N>::Descriptor;
    return {
        name, 
        "a number, 0 or more", 
        false,
        [](lua_State* L, int index, Descriptor& descriptor) {
            if (lua_type(L, index) != LUA_TNUMBER) return false;
            double value = lua_tonumber(L, index);
            if (!(value >= 0) || value > 1e9) return false;
            descriptor.*Field = (int)std::lround(value);
            return true;
        },
        [](lua_State* L, const Descriptor& descriptor) { lua_pushinteger(L, descriptor.*Field); },
        [](const Descriptor& a, const Descriptor& b) { return a.*Field == b.*Field; },
        apply
    };
}

// An optional {x, y} or {width, height}, a new table each time it's read
template <typename N, auto First, auto Second>
Property<N> pairProperty(const char* name, void (*apply)(N&)) {
    using Descriptor = typename Property<N>::Descriptor;
    return {
        name, 
        "a table of two numbers", 
        false,
        [](lua_State* L, int index, Descriptor& descriptor) {
            return readPair(L, index, descriptor.*First, descriptor.*Second);
        },
        [](lua_State* L, const Descriptor& descriptor) { pushPair(L, descriptor.*First, descriptor.*Second); },
        [](const Descriptor& a, const Descriptor& b) { return a.*First == b.*First && a.*Second == b.*Second; },
        apply
    };
}

// A read-only property
template <typename N>
Property<N> readOnly(Property<N> property) {
    property.set = nullptr;
    property.apply = nullptr;
    return property;
}

// Default properties of a ControlNode.
template <typename N>
std::vector<Property<N>> withDefaultProperties(std::vector<Property<N>> properties) {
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

// Default text properties of a ControlNode.
template <typename N>
std::vector<Property<N>> withDefaultTextProperties(std::vector<Property<N>> properties) {
    properties.push_back(countProperty<N, &DefaultDescriptor::TextSize>("TextSize", [](N& control) {
        setNativeTextSize(control.native->getNativeHandle(), control.properties.TextSize);
    }));
    return withDefaultProperties<N>(std::move(properties));
}

// Reads N's properties from the descriptor table at index
template <typename N>
void readDescriptor(lua_State* L, int index, typename Property<N>::Descriptor& descriptor) {
    for (const Property<N>& property : N::GetProperties()) {
        if (!property.set) continue;
        lua_getfield(L, index, property.name);
        if (lua_isnil(L, -1)) {
            if (property.required) {
                luaL_error(L, "%s descriptor needs %s, %s%s", N::TypeName, property.name, property.expected, DescriptorPath::suffix().c_str());
            }
        } else if (!property.set(L, -1, descriptor)) {
            luaL_error(L, "%s descriptor's %s must be %s, got %s%s", N::TypeName, property.name, property.expected,
                describeValue(L, -1).c_str(), DescriptorPath::suffix().c_str());
        }
        lua_pop(L, 1);
    }
}

// Fires the change signals for properties that have changed.
template <typename N>
void fireChanges(lua_State* L, N& control, const typename Property<N>::Descriptor& before) {
    if (control.applying) return;
    for (const Property<N>& property : N::GetProperties()) {
        if (property.equal(before, control.properties)) continue;
        property.push(L, control.properties);
        fireSignal(L, control, std::string("Changed:") + property.name, 1);
    }
}

} // namespace Luwow::Gui
