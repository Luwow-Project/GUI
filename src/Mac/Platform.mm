#import <Cocoa/Cocoa.h>
#import <objc/runtime.h>

#include "GuiModule.h"
#include "Panel.h"
#include "RibbonTab.h"
#include "Window.h"
#include "ControlNodes/Control.h"

#include <algorithm>
#include <cmath>
#include <functional>
#include <memory>
#include <unordered_map>
#include <vector>

// Stops a notification observer going when the view it's kept on goes
@interface LuwowObserverRemover : NSObject
@property (nonatomic, strong) id token;
@end

@implementation LuwowObserverRemover
- (void)dealloc {
    if (self.token) [[NSNotificationCenter defaultCenter] removeObserver:self.token];
}
@end

namespace Luwow::Gui {

namespace {

// The key of the view's LuwowObserverRemover
char ObserverKey = 0;

// The view the window's content view, a panel or a split view holds, such as the scroll view around a text view,
// which is what's shown
NSView* placedView(void* handle) {
    NSView* view = (__bridge NSView*)handle;
    NSView* content = [[view window] contentView];
    for (NSView* placed = view; [placed superview]; placed = [placed superview]) {
        NSView* holder = [placed superview];
        if (holder == content || [holder isKindOfClass:[LuwowPanelView class]] || [holder isKindOfClass:[NSSplitView class]]
            || [holder isKindOfClass:[LuwowRibbonPageView class]]) return placed;
    }
    return view;
}

// A few points more across than a caption's fitting size, so its text isn't cut off at the button's edge
constexpr CGFloat CaptionMargin = 4;

// The size a button's, text field's, pop-up button's or progress indicator's content needs: its fitting size, a few
// points wider. Zero for the others, whose content doesn't decide their size, and either way the content doesn't.
NSSize neededSize(NSView* view) {
    if (![view isKindOfClass:[NSControl class]] && ![view isKindOfClass:[NSProgressIndicator class]]) return NSZeroSize;
    NSSize fitting = [view fittingSize];
    if (fitting.width > 0) fitting.width += CaptionMargin;
    return fitting;
}

// Subviews by the rank of each in the map context points to
NSComparisonResult byRank(NSView* a, NSView* b, void* context) {
    const auto& ranks = *static_cast<const std::unordered_map<void*, NSInteger>*>(context);
    NSInteger first = ranks.at((__bridge void*)a);
    NSInteger second = ranks.at((__bridge void*)b);
    return first < second ? NSOrderedAscending : first > second ? NSOrderedDescending : NSOrderedSame;
}

} // namespace

void setNativeVisible(void* handle, bool visible) {
    if (handle) [placedView(handle) setHidden:!visible];
}

// A text view is made read-only, the controls disabled
void setNativeEnabled(void* handle, bool enabled) {
    if (!handle) return;
    id view = (__bridge id)handle;
    if ([view isKindOfClass:[NSTextView class]]) {
        [(NSTextView*)view setEditable:enabled];
    } else if ([view isKindOfClass:[NSControl class]]) {
        [(NSControl*)view setEnabled:enabled];
    }
}

// The system font of the size in points, which are pixels at 1x, for the views that have a font
void setNativeTextSize(void* handle, int size) {
    if (!handle) return;
    id view = (__bridge id)handle;
    if ([view respondsToSelector:@selector(setFont:)]) [view setFont:[NSFont systemFontOfSize:size]];
    fitView(handle);
}

// Its top left stays where it is, the size growing right and down
void fitView(void* view) {
    NSView* placed = placedView(view);
    NSSize needed = neededSize(placed);
    NSRect frame = [placed frame];
    if (frame.size.width >= needed.width && frame.size.height >= needed.height) return;
    frame.size.width = std::max(frame.size.width, needed.width);
    frame.size.height = std::max(frame.size.height, needed.height);
    [placed setFrame:frame];
}

void setNativeStacking(const std::vector<void*>& handles) {
    @autoreleasepool {
        NSView* front = placedView(handles.front());
        NSView* holder = [front superview];
        if (!holder) return;
        std::unordered_map<void*, NSInteger> rank;
        NSArray<NSView*>* subviews = [holder subviews];
        for (NSUInteger i = 0; i < [subviews count]; ++i) rank[(__bridge void*)subviews[i]] = (NSInteger)i;
        NSInteger behindAll = (NSInteger)[subviews count];
        for (size_t i = 0; i < handles.size(); ++i) {
            rank[(__bridge void*)placedView(handles[i])] = behindAll + (NSInteger)(handles.size() - i);
        }
        [holder sortSubviewsUsingFunction:byRank context:&rank];
    }
}

void watchNativeSize(void* handle, std::function<void()> resized) {
    @autoreleasepool {
        NSView* view = placedView(handle);
        [view setPostsFrameChangedNotifications:YES];
        auto shared = std::make_shared<std::function<void()>>(std::move(resized));
        id token = [[NSNotificationCenter defaultCenter] addObserverForName:NSViewFrameDidChangeNotification object:view queue:nil
            usingBlock:^(NSNotification* notification) {
                (void)notification;
                std::function<void()> handler = *shared;
                handler();
            }];
        LuwowObserverRemover* remover = [[LuwowObserverRemover alloc] init];
        remover.token = token;
        objc_setAssociatedObject(view, &ObserverKey, remover, OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    }
}

void setNativeBounds(void* handle, int left, int top, int width, int height) {
    [placedView(handle) setFrame:NSMakeRect(left, top, width, height)];
    fitView(handle);
}

// Its frame's, or the size its content needs where that's bigger
void getNativeSize(void* handle, int& width, int& height) {
    NSView* view = placedView(handle);
    NSSize size = [view frame].size;
    NSSize needed = neededSize(view);
    width = (int)std::ceil(std::max(size.width, needed.width));
    height = (int)std::ceil(std::max(size.height, needed.height));
}

// Drawn into a bitmap of CanvasImage's format, which Core Graphics calls little-endian 32 bit, alpha first and
// premultiplied
bool decodeImage(const void* data, size_t size, CanvasImage& image) {
    @autoreleasepool {
        NSData* bytes = [NSData dataWithBytesNoCopy:const_cast<void*>(data) length:size freeWhenDone:NO];
        NSBitmapImageRep* rep = [NSBitmapImageRep imageRepWithData:bytes];
        CGImageRef decoded = [rep CGImage];
        if (!decoded) return false;
        image.width = (int)CGImageGetWidth(decoded);
        image.height = (int)CGImageGetHeight(decoded);
        image.pixels.assign((size_t)image.width * image.height * 4, 0);
        CGColorSpaceRef space = CGColorSpaceCreateWithName(kCGColorSpaceSRGB);
        CGContextRef context = CGBitmapContextCreate(image.pixels.data(), image.width, image.height, 8, image.width * 4, space,
            kCGImageAlphaPremultipliedFirst | kCGBitmapByteOrder32Little);
        CGColorSpaceRelease(space);
        if (!context) return false;
        CGContextDrawImage(context, CGRectMake(0, 0, image.width, image.height), decoded);
        CGContextRelease(context);
        return true;
    }
}

// stop: takes effect once an event is handled, so an empty one is posted for it
void quitMainLoop() {
    [NSApp stop:nil];
    NSEvent* wake = [NSEvent otherEventWithType:NSEventTypeApplicationDefined location:NSZeroPoint modifierFlags:0
        timestamp:0 windowNumber:0 context:nil subtype:0 data1:0 data2:0];
    [NSApp postEvent:wake atStart:YES];
}

void GuiModule::startPlatform() {
    @autoreleasepool {
        [NSApplication sharedApplication];
        [NSApp setActivationPolicy:NSApplicationActivationPolicyRegular];
        showKeyWindowMenu();
        [[NSNotificationCenter defaultCenter] addObserverForName:NSApplicationDidBecomeActiveNotification object:nil
            queue:nil usingBlock:^(NSNotification* notification) {
                (void)notification;
                showKeyWindowMenu();
            }];
        [NSApp finishLaunching];
    }
}

bool GuiModule::post(const std::shared_ptr<MainThreadCall>& call) {
    std::shared_ptr<MainThreadCall> held = call;
    dispatch_async(dispatch_get_main_queue(), ^{
        held->run();
    });
    return true;
}

// The main queue's blocks, which other threads post, run as the run loop waits for an event
void GuiModule::runEvents(int milliseconds) {
    @autoreleasepool {
        NSDate* until = [NSDate dateWithTimeIntervalSinceNow:milliseconds / 1000.0];
        NSEvent* event = [NSApp nextEventMatchingMask:NSEventMaskAny untilDate:until inMode:NSDefaultRunLoopMode dequeue:YES];
        while (event) {
            [NSApp sendEvent:event];
            event = [NSApp nextEventMatchingMask:NSEventMaskAny untilDate:[NSDate distantPast] inMode:NSDefaultRunLoopMode dequeue:YES];
        }
    }
}

void GuiModule::runLoop() {
    @autoreleasepool {
        [NSApp activateIgnoringOtherApps:YES];
        [NSApp run];
    }
}

} // namespace Luwow::Gui
