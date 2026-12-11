#include "Window.h"
#include "Panel.h"
#include "MenuBar.h"
#include "Handle.h"

namespace Luwow::Gui::ControlNode {

namespace {

// The windows made, kept for the program's life. Never destroyed: at exit the platform may already be gone.
std::vector<std::shared_ptr<Control>>& windows() {
    static auto* list = new std::vector<std::shared_ptr<Control>>();
    return *list;
}

} // namespace

const std::vector<Property<Window>>& Window::GetProperties() {
    static const std::vector<Property<Window>> properties = {
        stringProperty<Window, &WindowDescriptor::Title>("Title", [](Window& window) {
            window.setTitle(window.properties.Title);
        }),
        pairProperty<Window, &WindowDescriptor::Left, &WindowDescriptor::Top>("Position", &Window::applyBounds),
        pairProperty<Window, &WindowDescriptor::Width, &WindowDescriptor::Height>("Size", &Window::applyBounds),
        readOnly(pairProperty<Window, &WindowDescriptor::ContentWidth, &WindowDescriptor::ContentHeight>("AbsoluteSize", nullptr)),
    };
    return properties;
}

void Window::pushHandle(lua_State* L) {
    Handle<Window>::Push(L, shared_from_this());
}

bool Window::acceptsChild(const Control& child) const {
    return Panel::holds(child) || dynamic_cast<const MenuBar*>(&child);
}

void Window::readProperties(lua_State* L, int index) {
    readDescriptor<Window>(L, index, properties);
}

// A window has one menu bar at most
std::string Window::refuseChild(const Control& child) const {
    if (dynamic_cast<const MenuBar*>(&child)) {
        for (const std::shared_ptr<Control>& existing : children) {
            if (dynamic_cast<const MenuBar*>(existing.get())) return "a Window has only one MenuBar";
        }
    }
    return Control::refuseChild(child);
}

namespace {

Window* rootWindow(Control& control) {
    Control* root = &control;
    while (root->parent) root = root->parent;
    return dynamic_cast<Window*>(root);
}

} // namespace

Window* Window::containing(Control& control) {
    Window* window = rootWindow(control);
    if (!window || !window->created || !window->isOpen()) return nullptr;
    return window;
}

bool Window::isClosed(Control& control) {
    Window* window = rootWindow(control);
    return window && window->created && !window->isOpen();
}

int Window::showMethod(lua_State* L, Window& window) {
    (void)L;
    window.show();
    return 0;
}

int Window::closeMethod(lua_State* L, Window& window) {
    (void)L;
    window.close();
    return 0;
}

void Window::opened() {
    windows().push_back(shared_from_this());
    readBounds();
}

void Window::boundsChanged() {
    if (!applyingBounds) syncFromNative(*this);
}

// The setters start from the bounds the window has now, so the other of Size and Position stays where
// the user left it
void Window::sync(lua_State* L) {
    WindowDescriptor before = properties;
    readBounds();
    fireChanges(L, *this, before);
}

void Window::applyBounds(Window& window) {
    const WindowDescriptor& p = window.properties;
    window.applyingBounds = true;
    window.setBounds(p.Left, p.Top, p.Width, p.Height);
    window.applyingBounds = false;
    window.readBounds();
}

void Window::readBounds() {
    if (!isOpen()) return;
    getBounds(properties.Left, properties.Top, properties.Width, properties.Height);
    getContentSize(properties.ContentWidth, properties.ContentHeight);
}

} // namespace Luwow::Gui::ControlNode
