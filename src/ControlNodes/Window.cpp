#include "Window.h"
#include "Panel.h"
#include "MenuBar.h"
#include "Handle.h"
#include "ILuauHost.h"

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
            window.native->setTitle(window.properties.Title);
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

const Window* rootWindow(const Control& control) {
    const Control* root = &control;
    while (root->parent) root = root->parent;
    return dynamic_cast<const Window*>(root);
}

} // namespace

IWindow* Window::containing(const Control& control) {
    const Window* window = rootWindow(control);
    if (!window || !window->native || !window->native->isOpen()) return nullptr;
    return window->native.get();
}

bool Window::isClosed(const Control& control) {
    const Window* window = rootWindow(control);
    return window && window->native && !window->native->isOpen();
}

int Window::show(lua_State* L, Window& window) {
    (void)L;
    window.native->show();
    return 0;
}

int Window::close(lua_State* L, Window& window) {
    (void)L;
    window.native->close();
    return 0;
}

void Window::createNative(lua_State* L, Control* parent, size_t position) {
    (void)L;
    (void)parent;
    (void)position;
    native.reset(module->createWindow(properties));
    windows().push_back(shared_from_this());
    readBounds();

    // Moved or resized by the user, or by the platform after setBounds
    std::weak_ptr<Control> weak = shared_from_this();
    native->onBoundsChanged = [weak] {
        std::shared_ptr<Control> control = weak.lock();
        Luwow::Engine::ILuauHost* host = controlHost();
        if (!control || !control->alive || !host) return;
        Window& window = static_cast<Window&>(*control);
        if (window.applyingBounds) return;
        Luwow::Engine::StateLock lock(host);
        window.sync(host->getMainState());
    };
    native->onClose = eventHandler(*this, "OnClose");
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
    window.native->setBounds(p.Left, p.Top, p.Width, p.Height);
    window.applyingBounds = false;
    window.readBounds();
}

void Window::readBounds() {
    if (!native || !native->isOpen()) return;
    native->getBounds(properties.Left, properties.Top, properties.Width, properties.Height);
    native->getContentSize(properties.ContentWidth, properties.ContentHeight);
}

} // namespace Luwow::Gui::ControlNode
