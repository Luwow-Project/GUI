#include <windows.h>
#include <commctrl.h>
#include "ProgressBar.h"
#include "Window.h"
#include <stdexcept>

namespace Luwow::Gui {

namespace {

// Its positions, which Value is a part of
constexpr int Steps = 10000;
// A marquee's step, in milliseconds
constexpr int MarqueeStep = 30;

} // namespace

std::shared_ptr<ControlNode::ProgressBar> ControlNode::ProgressBar::create() {
    return std::make_shared<Gui::ProgressBar>();
}

void ProgressBar::createNative(Control* parent, size_t position) {
    (void)position;
    window = windowOf(*parent);

    static bool registered = [] {
        INITCOMMONCONTROLSEX controls = { sizeof(INITCOMMONCONTROLSEX), ICC_PROGRESS_CLASS };
        return InitCommonControlsEx(&controls) != FALSE;
    }();
    (void)registered;

    hBar = CreateWindowExA(
        0,
        PROGRESS_CLASSA,
        "",
        WS_VISIBLE | WS_CHILD | WS_CLIPSIBLINGS,
        properties.Left,
        properties.Top,
        properties.Width,
        properties.Height,
        hostOf(*parent),
        NULL,
        GetModuleHandle(NULL),
        NULL
    );
    if (!hBar) {
        throw std::runtime_error("Failed to create progress bar");
    }
    SendMessageA(hBar, PBM_SETRANGE32, 0, Steps);
    setValue(properties.Value);
    if (properties.Indeterminate) setIndeterminate(true);
}

void ProgressBar::destroyNative() {
    if (window->isOpen()) DestroyWindow(hBar);
}

void ProgressBar::setValue(double value) {
    if (window->isOpen()) SendMessageA(hBar, PBM_SETPOS, (WPARAM)(value * Steps + 0.5), 0);
}

void ProgressBar::setIndeterminate(bool indeterminate) {
    if (!window->isOpen()) return;
    LONG_PTR style = GetWindowLongPtr(hBar, GWL_STYLE);
    if (indeterminate) {
        SetWindowLongPtr(hBar, GWL_STYLE, style | PBS_MARQUEE);
        SendMessageA(hBar, PBM_SETMARQUEE, TRUE, MarqueeStep);
    } else {
        SendMessageA(hBar, PBM_SETMARQUEE, FALSE, 0);
        SetWindowLongPtr(hBar, GWL_STYLE, style & ~(LONG_PTR)PBS_MARQUEE);
        setValue(properties.Value);
    }
}

void ProgressBar::setBounds(int left, int top, int width, int height) {
    if (window->isOpen()) MoveWindow(hBar, left, top, width, height, TRUE);
}

} // namespace Luwow::Gui
