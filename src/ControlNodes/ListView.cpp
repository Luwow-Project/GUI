#include "ListView.h"
#include "Handle.h"
#include "Window.h"

namespace Luwow::Gui::ControlNode {

namespace {

// Whether path leads to an item of items
bool leadsToItem(const std::vector<ListItem>& items, const std::vector<int>& path) {
    const std::vector<ListItem>* level = &items;
    for (size_t i = 0; i < path.size(); ++i) {
        if (path[i] < 1 || path[i] > (int)level->size()) return false;
        level = &(*level)[path[i] - 1].Children;
    }
    return true;
}

// The items of the list at index: strings, or {Text = string, Children = items?} tables
bool readItems(lua_State* L, int index, std::vector<ListItem>& items) {
    if (!lua_istable(L, index)) return false;
    index = lua_absindex(L, index);
    int count = (int)lua_objlen(L, index);
    for (int i = 1; i <= count; ++i) {
        lua_rawgeti(L, index, i);
        ListItem item;
        bool read = lua_type(L, -1) == LUA_TSTRING;
        if (read) {
            item.Text = lua_tostring(L, -1);
        } else if (lua_istable(L, -1)) {
            lua_getfield(L, -1, "Text");
            lua_getfield(L, -2, "Children");
            read = lua_type(L, -2) == LUA_TSTRING && (lua_isnil(L, -1) || readItems(L, -1, item.Children));
            if (read) item.Text = lua_tostring(L, -2);
            lua_pop(L, 2);
        }
        lua_pop(L, 1);
        if (!read) return false;
        items.push_back(std::move(item));
    }
    return true;
}

// An item without items under it as its text, and one with them as {Text, Children}
void pushItems(lua_State* L, const std::vector<ListItem>& items) {
    lua_createtable(L, (int)items.size(), 0);
    for (size_t i = 0; i < items.size(); ++i) {
        const ListItem& item = items[i];
        if (item.Children.empty()) {
            lua_pushlstring(L, item.Text.data(), item.Text.size());
        } else {
            lua_createtable(L, 0, 2);
            lua_pushlstring(L, item.Text.data(), item.Text.size());
            lua_setfield(L, -2, "Text");
            pushItems(L, item.Children);
            lua_setfield(L, -2, "Children");
        }
        lua_rawseti(L, -2, (int)i + 1);
    }
}

void applySelected(ListView& list) {
    std::vector<int> path = list.properties.SelectedIndex;
    for (int& position : path) --position;
    list.native->setSelected(path);
}

void applyItems(ListView& list) {
    list.native->setItems(list.properties.Items);
    applySelected(list);
}

Property<ListView> itemsProperty() {
    return {
        "Items", "a list of strings and { Text = string, Children = items? } tables", false,
        [](lua_State* L, int index, ListViewDescriptor& descriptor) {
            std::vector<ListItem> items;
            if (!readItems(L, index, items)) return false;
            descriptor.Items = std::move(items);
            if (!leadsToItem(descriptor.Items, descriptor.SelectedIndex)) descriptor.SelectedIndex.clear();
            return true;
        },
        [](lua_State* L, const ListViewDescriptor& descriptor) { pushItems(L, descriptor.Items); },
        [](const ListViewDescriptor& a, const ListViewDescriptor& b) { return a.Items == b.Items; },
        applyItems,
    };
}

Property<ListView> selectedIndexProperty() {
    return {
        "SelectedIndex", "the positions of an item at each level, or an empty table for none", false,
        [](lua_State* L, int index, ListViewDescriptor& descriptor) {
            if (!lua_istable(L, index)) return false;
            std::vector<int> path;
            int count = (int)lua_objlen(L, index);
            for (int i = 1; i <= count; ++i) {
                lua_rawgeti(L, index, i);
                double value = lua_isnumber(L, -1) ? lua_tonumber(L, -1) : 0;
                lua_pop(L, 1);
                if (value != (int)value) return false;
                path.push_back((int)value);
            }
            if (!leadsToItem(descriptor.Items, path)) return false;
            descriptor.SelectedIndex = std::move(path);
            return true;
        },
        [](lua_State* L, const ListViewDescriptor& descriptor) {
            const std::vector<int>& path = descriptor.SelectedIndex;
            lua_createtable(L, (int)path.size(), 0);
            for (size_t i = 0; i < path.size(); ++i) {
                lua_pushinteger(L, path[i]);
                lua_rawseti(L, -2, (int)i + 1);
            }
        },
        [](const ListViewDescriptor& a, const ListViewDescriptor& b) { return a.SelectedIndex == b.SelectedIndex; },
        applySelected,
    };
}

} // namespace

const std::vector<Property<ListView>>& ListView::GetProperties() {
    static const std::vector<Property<ListView>> properties = withDefaultTextProperties<ListView>({
        itemsProperty(),
        selectedIndexProperty(),
    });
    return properties;
}

void ListView::pushHandle(lua_State* L) {
    Handle<ListView>::Push(L, shared_from_this());
}

void ListView::readProperties(lua_State* L, int index) {
    readDescriptor<ListView>(L, index, properties);
}

void ListView::createNative(lua_State* L, Control* parent, size_t position) {
    (void)L;
    (void)position;
    native.reset(module->createListView(properties, nativeControl(*parent)));
    native->onSelectionChanged = syncHandler(*this);
}

void ListView::sync(lua_State* L) {
    ListViewDescriptor before = properties;
    properties.SelectedIndex = native->getSelected();
    for (int& position : properties.SelectedIndex) ++position;
    fireChanges(L, *this, before);
}

} // namespace Luwow::Gui::ControlNode
