#import <Cocoa/Cocoa.h>

#include "TextBox.h"
#include "Window.h"
#include <stdexcept>

@interface LuwowTextBoxDelegate : NSObject <NSTextFieldDelegate>
@property (nonatomic, assign) Luwow::Gui::TextBox* cppTextBox;
@end

@implementation LuwowTextBoxDelegate
- (void)controlTextDidChange:(NSNotification*)notification {
    (void)notification;
    if (self.cppTextBox) {
        self.cppTextBox->textDidChange();
    }
}

- (void)controlTextDidEndEditing:(NSNotification*)notification {
    NSInteger movement = [notification.userInfo[@"NSTextMovement"] integerValue];
    if (self.cppTextBox) {
        self.cppTextBox->committed(movement == NSReturnTextMovement);
    }
}
@end

namespace Luwow::Gui {

std::shared_ptr<ControlNode::TextBox> ControlNode::TextBox::create() {
    return std::make_shared<Gui::TextBox>();
}

void TextBox::createNative(Control* parent, size_t position) {
    (void)position;
    NSView* contentView = (__bridge NSView*)contentViewOf(*parent);
    if (!contentView) {
        throw std::runtime_error("Parent window has no content view");
    }

    @autoreleasepool {
        NSRect frame = NSMakeRect(properties.Left, properties.Top, properties.Width, properties.Height);
        NSTextField* field = [[NSTextField alloc] initWithFrame:frame];
        [field setStringValue:[NSString stringWithUTF8String:properties.Text.c_str()]];
        [field setEditable:YES];
        [field setSelectable:YES];
        [field setBezeled:YES];
        [field setBordered:YES];

        LuwowTextBoxDelegate* delegate = [[LuwowTextBoxDelegate alloc] init];
        delegate.cppTextBox = this;
        [field setDelegate:delegate];

        [contentView addSubview:field];

        nativeField = (__bridge_retained void*)field;
        nativeDelegate = (__bridge_retained void*)delegate;
    }
    fitView(nativeField);
}

void TextBox::destroyNative() {
    @autoreleasepool {
        if (nativeField) {
            NSTextField* field = (__bridge NSTextField*)nativeField;
            [field setDelegate:nil];
            [field removeFromSuperview];
        }
        if (nativeDelegate) {
            LuwowTextBoxDelegate* delegate = (__bridge_transfer LuwowTextBoxDelegate*)nativeDelegate;
            nativeDelegate = nullptr;
            delegate.cppTextBox = nullptr;
        }
        if (nativeField) {
            id field = (__bridge_transfer id)nativeField;
            nativeField = nullptr;
            (void)field;
        }
    }
}

void TextBox::setText(const std::string& text) {
    NSTextField* field = (__bridge NSTextField*)nativeField;
    updating = true;
    [field setStringValue:[NSString stringWithUTF8String:text.c_str()]];
    updating = false;
}

std::string TextBox::getText() const {
    NSTextField* field = (__bridge NSTextField*)nativeField;
    NSString* value = [field stringValue];
    if (!value) return {};
    const char* utf8 = [value UTF8String];
    return utf8 ? std::string(utf8) : std::string();
}

void TextBox::setBounds(int left, int top, int width, int height) {
    NSTextField* field = (__bridge NSTextField*)nativeField;
    [field setFrame:NSMakeRect(left, top, width, height)];
    fitView(nativeField);
}

void TextBox::textDidChange() {
    if (!updating) textChanged();
}

} // namespace Luwow::Gui
