#pragma once

#include "Control.h"
#include "Property.h"

namespace Luwow::Gui::ControlNode {

// A window, the root of a tree
class Window : public Control {
public:
    static constexpr const char* TypeName = "Window";
    static const std::vector<Property<Window>>& GetProperties();
    // Made by the platform, as its kind of Window
    static std::shared_ptr<Window> create();

    template <typename H>
    static std::vector<typename H::MethodDef> Methods() {
        return {
            { "show", &H::template invoke<&Window::showMethod> },
            { "close", &H::template invoke<&Window::closeMethod> },
        };
    }

    // The window the control is in while it's open, nullptr once it's closed or when the control is detached
    static Window* containing(Control& control);
    // Whether the control is in a window that's closed
    static bool isClosed(Control& control);

    const char* typeName() const override { return TypeName; }
    void pushHandle(lua_State* L) override;
    bool takesChildren() const override { return true; }
    bool acceptsChild(const Control& child) const override;
    std::string refuseChild(const Control& child) const override;
    void readProperties(lua_State* L, int index) override;
    void sync(lua_State* L) override;
    std::vector<const char*> events() const override { return { "OnClose" }; }

    WindowDescriptor properties;

protected:
    // The platform's
    virtual void show() = 0;
    virtual void close() = 0;
    // Whether the window is still on screen, false once it's closed
    virtual bool isOpen() const = 0;
    virtual void setTitle(const std::string& title) = 0;
    virtual void getBounds(int& left, int& top, int& width, int& height) const = 0;
    virtual void getContentSize(int& width, int& height) const = 0;

    // For the platform
    // Its native window was made: it's kept for the program's life, and its bounds are read from it
    void opened();
    // The user or the platform moved or resized it
    void boundsChanged();
    // It closed, by close() or the user
    void closed() { fireFromNative(*this, "OnClose"); }

private:
    // window:show() and window:close()
    static int showMethod(lua_State* L, Window& window);
    static int closeMethod(lua_State* L, Window& window);
    // Gives the native control the bounds set, then reads back the ones it took
    static void applyBounds(Window& window);
    // Reads the window's bounds as they are on screen into its properties
    void readBounds();

    // Set while the window's own setBounds runs, whose changes the setter fires itself
    bool applyingBounds = false;
};

} // namespace Luwow::Gui::ControlNode
