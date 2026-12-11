#include <windows.h>
#include <commctrl.h>
#include "ListView.h"
#include "Window.h"
#include <stdexcept>

namespace Luwow::Gui {

namespace {

// A tree's lines and buttons, which a list without items under its items goes without
constexpr LONG_PTR TreeStyles = TVS_HASLINES | TVS_HASBUTTONS | TVS_LINESATROOT;

void insertItems(HWND tree, HTREEITEM parent, const std::vector<ListItem>& items) {
    for (const ListItem& item : items) {
        TVINSERTSTRUCTA insert = {};
        insert.hParent = parent;
        insert.hInsertAfter = TVI_LAST;
        insert.item.mask = TVIF_TEXT;
        insert.item.pszText = const_cast<char*>(item.Text.c_str());
        auto inserted = reinterpret_cast<HTREEITEM>(SendMessageA(tree, TVM_INSERTITEMA, 0, reinterpret_cast<LPARAM>(&insert)));
        if (inserted) insertItems(tree, inserted, item.Children);
    }
}

bool hasChildren(const std::vector<ListItem>& items) {
    for (const ListItem& item : items) {
        if (!item.Children.empty()) return true;
    }
    return false;
}

} // namespace

std::shared_ptr<ControlNode::ListView> ControlNode::ListView::create() {
    return std::make_shared<Gui::ListView>();
}

void ListView::createNative(Control* parent, size_t position) {
    (void)position;
    window = windowOf(*parent);

    static bool initialized = [] {
        INITCOMMONCONTROLSEX controls = { sizeof(INITCOMMONCONTROLSEX), ICC_TREEVIEW_CLASSES };
        return InitCommonControlsEx(&controls) != FALSE;
    }();
    (void)initialized;

    id = window->registerControl(*this, notified);

    HWND hParent = hostOf(*parent);
    hTree = CreateWindowExA(
        WS_EX_CLIENTEDGE,
        WC_TREEVIEWA,
        "",
        WS_TABSTOP | WS_VISIBLE | WS_CHILD | WS_CLIPSIBLINGS | TVS_SHOWSELALWAYS | TVS_DISABLEDRAGDROP,
        properties.Left,
        properties.Top,
        properties.Width,
        properties.Height,
        hParent,
        (HMENU)(UINT_PTR)id,
        (HINSTANCE)GetWindowLongPtr(hParent, GWLP_HINSTANCE),
        NULL
    );
    if (!hTree) {
        window->unregisterControl(id);
        throw std::runtime_error("Failed to create list view");
    }
    setItems(properties.Items);
    std::vector<int> path = properties.SelectedIndex;
    for (int& position : path) --position;
    setSelected(path);
}

void ListView::destroyNative() {
    window->unregisterControl(id);
    if (window->isOpen()) DestroyWindow(hTree);
}

void ListView::setItems(const std::vector<ListItem>& items) {
    if (!window->isOpen()) return;
    updating = true;
    SendMessageA(hTree, WM_SETREDRAW, FALSE, 0);
    TreeView_DeleteAllItems(hTree);
    LONG_PTR style = GetWindowLongPtr(hTree, GWL_STYLE) & ~TreeStyles;
    SetWindowLongPtr(hTree, GWL_STYLE, hasChildren(items) ? style | TreeStyles : style);
    insertItems(hTree, TVI_ROOT, items);
    SendMessageA(hTree, WM_SETREDRAW, TRUE, 0);
    InvalidateRect(hTree, NULL, TRUE);
    updating = false;
}

void ListView::setSelected(const std::vector<int>& path) {
    if (!window->isOpen()) return;
    HTREEITEM item = path.empty() ? NULL : TreeView_GetRoot(hTree);
    for (size_t level = 0; item && level < path.size(); ++level) {
        if (level > 0) item = TreeView_GetChild(hTree, item);
        for (int i = 0; item && i < path[level]; ++i) item = TreeView_GetNextSibling(hTree, item);
    }
    updating = true;
    TreeView_SelectItem(hTree, item);
    if (item) TreeView_EnsureVisible(hTree, item);
    updating = false;
}

std::vector<int> ListView::getSelected() const {
    std::vector<int> path;
    if (!window->isOpen()) return path;
    for (HTREEITEM item = TreeView_GetSelection(hTree); item; item = TreeView_GetParent(hTree, item)) {
        int position = 0;
        for (HTREEITEM sibling = TreeView_GetPrevSibling(hTree, item); sibling; sibling = TreeView_GetPrevSibling(hTree, sibling)) {
            ++position;
        }
        path.insert(path.begin(), position);
    }
    return path;
}

void ListView::setBounds(int left, int top, int width, int height) {
    if (window->isOpen()) MoveWindow(hTree, left, top, width, height, TRUE);
}

void ListView::notified(Control& control, UINT code) {
    auto& list = static_cast<ListView&>(control);
    if ((code == TVN_SELCHANGEDA || code == TVN_SELCHANGEDW) && !list.updating) list.selectionChanged();
}

} // namespace Luwow::Gui
