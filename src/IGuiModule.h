#pragma once

#include "ILuauModule.h"
#include <functional>

namespace Luwow::Engine {
class ILuauHost;
}

namespace Luwow::Gui {

// The topics other libraries request the gui library's services on, through the host
namespace Topics {
    // Replies with the native handle of the control at the top of message.state's stack, getNativeHandle's, as
    // "<Type> <address>" in message.data, the address in decimal and 0 while the control is detached or its
    // window is closed. Result is 1 for a control, and stays 0 for anything else.
    inline constexpr const char* NativeHandle = "gui-native-handle";
    // Runs a function on the main thread, where the native controls are used, and waits for it. message.data is
    // "<function> <context>", the decimal addresses of a void (*)(void*) and what it's called with. Result is 1
    // once it ran, and stays 0 when the main loop has ended.
    inline constexpr const char* RunOnMainThread = "gui-run-on-main-thread";
}

// Interface for the GUI API consistent across platforms
class IGuiModule : public Luwow::Engine::ILuauModule {
public:
    virtual ~IGuiModule() = default;
    virtual Luwow::Engine::ILuauHost* getHost() const = 0;
    virtual bool isMainThread() const = 0;
    // Runs work on the main thread and waits for it, releasing the state lock meanwhile, or with later runs it once
    // what runs there now is over, without waiting.
    virtual bool runOnMainThread(const std::function<void()>& work, bool later = false) = 0;
};

} // namespace Luwow::Gui
