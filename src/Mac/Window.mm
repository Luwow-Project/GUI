#import <Cocoa/Cocoa.h>

#include "Window.h"
#include "MenuBar.h"
#include <stdexcept>
#include <string>
#include "lua.h"
#include "lualib.h"

@interface LuwowFlippedContentView : NSView
@end

@implementation LuwowFlippedContentView
- (BOOL)isFlipped {
    return YES;
}
@end

@interface LuwowWindowDelegate : NSObject <NSWindowDelegate>
@property (nonatomic, assign) Luwow::Gui::Window* owner;
@end

@implementation LuwowWindowDelegate
- (void)windowWillClose:(NSNotification*)notification {
    (void)notification;
    if (self.owner) self.owner->willClose();
    Luwow::Gui::showKeyWindowMenu();
}

- (void)windowDidMove:(NSNotification*)notification {
    (void)notification;
    if (self.owner) self.owner->boundsChanged();
}

- (void)windowDidResize:(NSNotification*)notification {
    (void)notification;
    if (self.owner) self.owner->boundsChanged();
}

- (void)windowDidBecomeKey:(NSNotification*)notification {
    (void)notification;
    Luwow::Gui::showKeyWindowMenu();
}
@end

namespace Luwow::Gui {

std::shared_ptr<ControlNode::Window> ControlNode::Window::create() {
    return std::make_shared<Gui::Window>();
}

void* contentViewOf(Control& parent) {
    if (auto* window = dynamic_cast<Window*>(&parent)) return window->getNativeContentView();
    return parent.getNativeHandle();
}

void Window::createNative(Control* parent, size_t position) {
    (void)parent;
    (void)position;
    @autoreleasepool {
        NSScreen* screen = [NSScreen mainScreen];
        NSRect screenFrame = [screen frame];
        CGFloat y = NSHeight(screenFrame) - properties.Top - properties.Height;
        NSRect frame = NSMakeRect(properties.Left, y, properties.Width, properties.Height);

        NSWindowStyleMask style = NSWindowStyleMaskTitled | NSWindowStyleMaskClosable | NSWindowStyleMaskMiniaturizable
            | NSWindowStyleMaskResizable;
        NSWindow* window = [[NSWindow alloc] initWithContentRect:frame styleMask:style backing:NSBackingStoreBuffered defer:NO];
        [window setTitle:[NSString stringWithUTF8String:properties.Title.c_str()]];
        [window setReleasedWhenClosed:NO];

        NSRect contentBounds = [[window contentView] bounds];
        LuwowFlippedContentView* cv = [[LuwowFlippedContentView alloc] initWithFrame:contentBounds];
        [window setContentView:cv];

        LuwowWindowDelegate* delegate = [[LuwowWindowDelegate alloc] init];
        delegate.owner = this;
        [window setDelegate:delegate];

        nativeWindow = (__bridge_retained void*)window;
        nativeDelegate = (__bridge_retained void*)delegate;
    }
    opened();
}

void Window::destroyNative() {
    @autoreleasepool {
        if (nativeDelegate) {
            ((__bridge LuwowWindowDelegate*)nativeDelegate).owner = nullptr;
        }
        if (nativeWindow && open) {
            [(__bridge NSWindow*)nativeWindow close];
            willClose();
        }
        if (nativeDelegate) {
            id delegate = (__bridge_transfer id)nativeDelegate;
            nativeDelegate = nullptr;
            (void)delegate;
        }
        if (nativeWindow) {
            id window = (__bridge_transfer id)nativeWindow;
            nativeWindow = nullptr;
            (void)window;
        }
    }
}

void Window::show() {
    NSWindow* w = (__bridge NSWindow*)nativeWindow;
    if (!w) {
        throw std::runtime_error("Window not found");
    }
    if (!open) {
        return;
    }
    if (!shown) {
        shown = true;
        windowShown();
    }
    [w makeKeyAndOrderFront:nil];
    showKeyWindowMenu();
}

void Window::willClose() {
    open = false;
    if (shown) {
        shown = false;
        windowClosed();
        closed();
    }
}

void Window::setMenu(void* menu) {
    nativeMenu = menu;
    showKeyWindowMenu();
}

void showKeyWindowMenu() {
    @autoreleasepool {
        NSMutableArray<NSWindow*>* candidates = [NSMutableArray array];
        if ([NSApp keyWindow]) [candidates addObject:[NSApp keyWindow]];
        [candidates addObjectsFromArray:[NSApp orderedWindows]];
        Window* chosen = nullptr;
        for (NSWindow* w in candidates) {
            id delegate = [w delegate];
            if (![delegate isKindOfClass:[LuwowWindowDelegate class]]) continue;
            Window* owner = ((LuwowWindowDelegate*)delegate).owner;
            if (owner && owner->isOpen() && owner->getMenu()) { chosen = owner; break; }
        }
        NSMenu* menu = (__bridge NSMenu*)(chosen ? chosen->getMenu() : defaultMainMenu());
        if ([NSApp mainMenu] != menu) [NSApp setMainMenu:menu];
    }
}

void Window::close() {
    NSWindow* w = (__bridge NSWindow*)nativeWindow;
    if (!w || !open) {
        return;
    }
    [w close];
    willClose();
}

void Window::setTitle(const std::string& title) {
    NSWindow* w = (__bridge NSWindow*)nativeWindow;
    if (!w || !open) {
        return;
    }
    [w setTitle:[NSString stringWithUTF8String:title.c_str()]];
}

// Left and Top are from the screen's top left, as on Windows, and the size is the content's
void Window::setBounds(int left, int top, int width, int height) {
    NSWindow* w = (__bridge NSWindow*)nativeWindow;
    if (!w || !open) {
        return;
    }
    NSRect screenFrame = [[NSScreen mainScreen] frame];
    CGFloat y = NSHeight(screenFrame) - top - height;
    NSRect content = NSMakeRect(left, y, width, height);
    [w setFrame:[w frameRectForContentRect:content] display:YES];
}

// As setBounds takes them: the content's size, from the screen's top left
void Window::getBounds(int& left, int& top, int& width, int& height) const {
    NSWindow* w = (__bridge NSWindow*)nativeWindow;
    if (!w || !open) {
        return;
    }
    NSRect content = [w contentRectForFrameRect:[w frame]];
    NSRect screenFrame = [[NSScreen mainScreen] frame];
    left = (int)NSMinX(content);
    width = (int)NSWidth(content);
    height = (int)NSHeight(content);
    top = (int)(NSHeight(screenFrame) - NSMaxY(content));
}

void Window::getContentSize(int& width, int& height) const {
    NSWindow* w = (__bridge NSWindow*)nativeWindow;
    if (!w || !open) {
        return;
    }
    NSSize size = [[w contentView] frame].size;
    width = (int)size.width;
    height = (int)size.height;
}

void* Window::getNativeContentView() const {
    NSWindow* w = (__bridge NSWindow*)nativeWindow;
    if (!w) {
        return nullptr;
    }
    return (__bridge void*)[w contentView];
}

} // namespace Luwow::Gui
