#import <Cocoa/Cocoa.h>

#include "ControlNodes/ProgressBar.h"
#include "Window.h"
#include <stdexcept>

namespace Luwow::Gui {

void ProgressBar::createNative(Control* parent, size_t position) {
    (void)position;
    NSView* contentView = (__bridge NSView*)contentViewOf(*parent);
    if (!contentView) {
        throw std::runtime_error("Parent window has no content view");
    }

    @autoreleasepool {
        NSRect frame = NSMakeRect(properties.Left, properties.Top, properties.Width, properties.Height);
        NSProgressIndicator* bar = [[NSProgressIndicator alloc] initWithFrame:frame];
        [bar setStyle:NSProgressIndicatorStyleBar];
        [bar setMinValue:0];
        [bar setMaxValue:1];
        [bar setDoubleValue:properties.Value];
        [contentView addSubview:bar];
        nativeView = (__bridge_retained void*)bar;
    }
    fitView(nativeView);
    if (properties.Indeterminate) setIndeterminate(true);
}

void ProgressBar::destroyNative() {
    @autoreleasepool {
        if (!nativeView) return;
        NSProgressIndicator* bar = (__bridge_transfer NSProgressIndicator*)nativeView;
        nativeView = nullptr;
        [bar stopAnimation:nil];
        [bar removeFromSuperview];
    }
}

void* ProgressBar::getNativeHandle() const {
    return nativeView;
}

void ProgressBar::setValue(double value) {
    [(__bridge NSProgressIndicator*)nativeView setDoubleValue:value];
}

void ProgressBar::setIndeterminate(bool indeterminate) {
    NSProgressIndicator* bar = (__bridge NSProgressIndicator*)nativeView;
    [bar setIndeterminate:indeterminate];
    if (indeterminate) [bar startAnimation:nil];
    else [bar stopAnimation:nil];
}

void ProgressBar::setBounds(int left, int top, int width, int height) {
    [(__bridge NSView*)nativeView setFrame:NSMakeRect(left, top, width, height)];
    fitView(nativeView);
}

} // namespace Luwow::Gui
