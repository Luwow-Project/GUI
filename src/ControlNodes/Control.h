#pragma once

#include "Descriptors.h"
#include "IGuiModule.h"
#include "Natives.h"
#include <cstddef>
#include <functional>
#include <memory>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

struct lua_State;

namespace Luwow::Gui {

// A descriptor made into a control at runtime, with its children as controls too. A control has its native control while
// it's in a window's tree, and is detached, its properties kept for its native control, until it's added to one.
class Control : public std::enable_shared_from_this<Control> {
public:
    // Its children that are still held become detached, and it lets go of the signals it still has
    virtual ~Control();

    std::string name;
    // Where it goes among the siblings of a Children table, lower first
    double order = 0;
    Control* parent = nullptr;
    std::vector<std::shared_ptr<Control>> children;
    bool alive = true;
    // When a property change is being applied to the native control
    bool applying = false;
    // Whether it has its native control, from createNative to destroyNative
    bool created = false;
    int absoluteWidth = 0;
    int absoluteHeight = 0;
    // Registry refs of the control's signals, by event name or "Changed:<property>"
    std::unordered_map<std::string, int> signals;

    // The descriptor's Type, and the name of the handle's class
    virtual const char* typeName() const = 0;
    // Pushes a new handle of the control
    virtual void pushHandle(lua_State* L) = 0;

    // Whether the control has Children, and which kinds they can be. None by default.
    virtual bool takesChildren() const { return false; }
    virtual bool acceptsChild(const Control& child) const { (void)child; return false; }
    // Why child can't be added to the control, empty when it can
    virtual std::string refuseChild(const Control& child) const;
    // Every event the control fires. None by default.
    virtual std::vector<const char*> events() const { return {}; }
    // The bounds and state of a control in a window, which its native control is made with.
    virtual const DefaultDescriptor* defaultDescriptor() const { return nullptr; }

    // Reads the properties of the descriptor table at index
    virtual void readProperties(lua_State* L, int index) = 0;
    // Its children's native controls were made, or one was added or taken away, or one of their properties or its
    // own was set, for a control that lays its children out.
    virtual void childrenChanged() {}
    // Brings the properties up to date with what the user changed on screen, firing their Changed
    // signals. Nothing changes them by default.
    virtual void sync(lua_State* L) { (void)L; }

    // The platform's part
    // Makes the control's native control from its properties, at position among parent's children. The parent's
    // window is open.
    virtual void createNative(Control* parent, size_t position) = 0;
    // Destroys the control's native control, its children's being already gone
    virtual void destroyNative() = 0;
    // The platform's object of its native control, for other libraries to build on
    virtual void* getNativeHandle() const = 0;
    // Moves and sizes its native control among its siblings, for a control in a window. Nothing by default, for one
    // that has no bounds.
    virtual void setBounds(int left, int top, int width, int height) { (void)left; (void)top; (void)width; (void)height; }
};

// The host the controls' state belongs to, nullptr once the controls are stopped
Luwow::Engine::ILuauHost* controlHost();
// Called after the gui's loop ended
void stopControls();
// The gui module the controls belong to
IGuiModule* controlModule();
// Destroys the native controls of a window's tree, deepest first, and
// disconnects their signals' handlers. The controls keep their properties and their places, and the window stays
// created, so nothing can be added to it.
void releaseClosedWindow(lua_State* L, Control& window);

// For the platform, on the main thread once the control has its native control: the user changed it, so its properties
// are brought up to date
void syncFromNative(Control& control);
// For the platform, on the main thread once the control has its native control: fires its event with the values push
// pushes, none without it
void fireFromNative(Control& control, const char* event, const std::function<int(lua_State*)>& push = nullptr);

void setNativeVisible(void* handle, bool visible);
void setNativeEnabled(void* handle, bool enabled);
// Sets the height of its text in pixels, 0 for the platform's
void setNativeTextSize(void* handle, int size);
// Stacks the native controls of siblings by their handles, the first in front of the rest
void setNativeStacking(const std::vector<void*>& handles);
// Runs resized on the main thread each time the native control's size on screen changes, until it's destroyed
void watchNativeSize(void* handle, std::function<void()> resized);
// Moves and sizes it among its siblings, for a control that lays its children out
void setNativeBounds(void* handle, int left, int top, int width, int height);
// The size it has on screen, which the platform may have made other than its Size
void getNativeSize(void* handle, int& width, int& height);

// The platform's object of the control's native control, nullptr while it's detached or its window is closed
void* nativeHandle(Control& control);

// The control's handle, the same userdata each time while one is held
void pushControl(lua_State* L, const std::shared_ptr<Control>& control);
// The control of a handle of any kind at index, nullptr for anything else
std::shared_ptr<Control> controlArg(lua_State* L, int index);
// Makes the descriptor table at index into a control with its children, under parent at position or detached
// without one. They get their native controls when they're in a window's tree. A control keyed in its parent's
// Children is named by the key.
std::shared_ptr<Control> buildControl(lua_State* L, int index, Control* parent, size_t position, const char* key = nullptr);
// Adds the detached control to parent at position, making its tree's native controls when parent is in a window
void attachControl(lua_State* L, const std::shared_ptr<Control>& control, Control& parent, size_t position);
// Sets the control's parent to a different control.
int setControlParent(lua_State* L, Control& control);
// gui.createComponent(descriptor), the control of any descriptor Type with its Children
int createComponent(lua_State* L);
// Takes the child at index and its children away
void removeChild(lua_State* L, Control& parent, size_t index);
// Where a child goes or is: a 1-based position, the child itself, or for removal its name
size_t positionOf(lua_State* L, Control& parent, int index, bool inserting);
std::shared_ptr<Control> childNamed(Control& control, const char* name);

// The control's signal, made the first time it's asked for
void pushSignal(lua_State* L, Control& control, const std::string& key);
// Fires the control's signal with the nargs values on top of the stack, which are popped. Nothing fires for
// a signal nothing asked for.
void fireSignal(lua_State* L, Control& control, const std::string& key, int nargs);

// Calls the function at index 1 with the values above it on the main thread, returning its results
int callFunctionOnMainThread(lua_State* L);

// Registers the handles and the signals they use on the state
void registerControls(lua_State* L, Luwow::Engine::ILuauHost* host, IGuiModule* gui);

// Runs function on the main thread with the call's arguments and returns its results. The function gets
// the running closure's first upvalue as its own. Another thread waits for it, its state lock released.
int callOnMainThread(lua_State* L, int (*function)(lua_State*));

} // namespace Luwow::Gui
