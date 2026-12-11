#import <Cocoa/Cocoa.h>

#include "Button.h"
#include "Window.h"
#include <stdexcept>

@interface LuwowButtonTarget : NSObject
@property (nonatomic, assign) Luwow::Gui::Button* cppButton;
@end

@implementation LuwowButtonTarget
- (void)clicked:(id)sender {
    (void)sender;
    if (self.cppButton) {
        self.cppButton->pressed();
    }
}
@end

namespace Luwow::Gui {

std::shared_ptr<ControlNode::Button> ControlNode::Button::create() {
    return std::make_shared<Gui::Button>();
}

void Button::createNative(Control* parent, size_t position) {
    (void)position;
    NSView* contentView = (__bridge NSView*)contentViewOf(*parent);
    if (!contentView) {
        throw std::runtime_error("Parent window has no content view");
    }

    @autoreleasepool {
        NSRect frame = NSMakeRect(properties.Left, properties.Top, properties.Width, properties.Height);
        NSButton* button = [[NSButton alloc] initWithFrame:frame];
        [button setTitle:[NSString stringWithUTF8String:properties.Caption.c_str()]];
        [button setButtonType:NSButtonTypeMomentaryPushIn];
        [button setBezelStyle:NSBezelStyleRounded];

        LuwowButtonTarget* target = [[LuwowButtonTarget alloc] init];
        target.cppButton = this;
        [button setTarget:target];
        [button setAction:@selector(clicked:)];

        [contentView addSubview:button];

        nativeButton = (__bridge_retained void*)button;
        nativeTarget = (__bridge_retained void*)target;
    }
    fitView(nativeButton);
}

void Button::destroyNative() {
    @autoreleasepool {
        if (nativeButton) {
            NSButton* button = (__bridge NSButton*)nativeButton;
            [button setTarget:nil];
            [button removeFromSuperview];
        }
        if (nativeTarget) {
            LuwowButtonTarget* target = (__bridge_transfer LuwowButtonTarget*)nativeTarget;
            nativeTarget = nullptr;
            target.cppButton = nullptr;
        }
        if (nativeButton) {
            id button = (__bridge_transfer id)nativeButton;
            nativeButton = nullptr;
            (void)button;
        }
    }
}

void Button::setCaption(const std::string& caption) {
    NSButton* button = (__bridge NSButton*)nativeButton;
    [button setTitle:[NSString stringWithUTF8String:caption.c_str()]];
    fitView(nativeButton);
}

void Button::setBounds(int left, int top, int width, int height) {
    NSButton* button = (__bridge NSButton*)nativeButton;
    [button setFrame:NSMakeRect(left, top, width, height)];
    fitView(nativeButton);
}

} // namespace Luwow::Gui
