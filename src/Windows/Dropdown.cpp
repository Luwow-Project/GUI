#include <windows.h>
#include "Dropdown.h"
#include "Window.h"
#include <stdexcept>

namespace Luwow::Gui {

namespace {

// A combo box's height takes in its list, so the list opens this far below the height asked for
constexpr int ListHeight = 200;

} // namespace

std::shared_ptr<ControlNode::Dropdown> ControlNode::Dropdown::create() {
    return std::make_shared<Gui::Dropdown>();
}

void Dropdown::createNative(Control* parent, size_t position) {
    (void)position;
    window = windowOf(*parent);

    id = window->registerControl(*this, notified);

    HWND hParent = hostOf(*parent);
    hCombo = CreateWindowExA(
        0,
        "COMBOBOX",
        "",
        WS_TABSTOP | WS_VISIBLE | WS_CHILD | WS_CLIPSIBLINGS | WS_VSCROLL | CBS_DROPDOWNLIST,
        properties.Left,
        properties.Top,
        properties.Width,
        properties.Height + ListHeight,
        hParent,
        (HMENU)(UINT_PTR)id,
        (HINSTANCE)GetWindowLongPtr(hParent, GWLP_HINSTANCE),
        NULL
    );
    if (!hCombo) {
        window->unregisterControl(id);
        throw std::runtime_error("Failed to create dropdown");
    }
    setItems(properties.Items);
    setSelected(properties.SelectedIndex - 1);
}

void Dropdown::destroyNative() {
    window->unregisterControl(id);
    if (window->isOpen()) DestroyWindow(hCombo);
}

void Dropdown::setItems(const std::vector<std::string>& items) {
    if (!window->isOpen()) return;
    SendMessageA(hCombo, CB_RESETCONTENT, 0, 0);
    for (const std::string& item : items) SendMessageA(hCombo, CB_ADDSTRING, 0, (LPARAM)item.c_str());
}

void Dropdown::setSelected(int index) {
    if (window->isOpen()) SendMessageA(hCombo, CB_SETCURSEL, (WPARAM)index, 0);
}

int Dropdown::getSelected() const {
    if (!window->isOpen()) return -1;
    LRESULT index = SendMessageA(hCombo, CB_GETCURSEL, 0, 0);
    return index == CB_ERR ? -1 : (int)index;
}

void Dropdown::setBounds(int left, int top, int width, int height) {
    if (window->isOpen()) MoveWindow(hCombo, left, top, width, height + ListHeight, TRUE);
}

void Dropdown::notified(Control& control, UINT code) {
    if (code == CBN_SELCHANGE) static_cast<Dropdown&>(control).selectionChanged();
}

} // namespace Luwow::Gui
