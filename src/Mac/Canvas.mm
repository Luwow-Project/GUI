#import <Cocoa/Cocoa.h>

#include "Canvas.h"
#include "Window.h"
#include <algorithm>
#include <cmath>
#include <stdexcept>

using Luwow::Gui::PointerData;
using Luwow::Gui::PointerPhase;

// A mouse button pressed on a view sends it the release too, wherever it is
@interface LuwowCanvasView : NSView {
    CGContextRef backing;
    NSSize backingSize;
    CGFloat backingScale;
}
@property (nonatomic, assign) Luwow::Gui::Canvas* cppCanvas;
@property (nonatomic, strong) NSFont* font;
@property (nonatomic, assign) BOOL stale;
@end

@implementation LuwowCanvasView
- (instancetype)initWithFrame:(NSRect)frame {
    self = [super initWithFrame:frame];
    if (self) _stale = YES;
    return self;
}

- (void)dealloc {
    if (backing) CGContextRelease(backing);
}

- (BOOL)isFlipped {
    return YES;
}

- (void)setFont:(NSFont*)font {
    _font = font;
    [self redraw];
}

- (void)redraw {
    self.stale = YES;
    [self setNeedsDisplay:YES];
}

// Drawn on its bitmap while that's up to date, otherwise all of it is drawn when it's next drawn
- (void)drawShape:(const Luwow::Gui::CanvasShape&)shape {
    CGFloat scale = [self window] ? [[self window] backingScaleFactor] : 1;
    if (self.stale || !backing || !NSEqualSizes(backingSize, [self bounds].size) || backingScale != scale) {
        [self redraw];
        return;
    }
    [self setNeedsDisplayInRect:[self paintOnBacking:shape]];
}

- (NSRect)paintOnBacking:(const Luwow::Gui::CanvasShape&)shape {
    [NSGraphicsContext saveGraphicsState];
    [NSGraphicsContext setCurrentContext:[NSGraphicsContext graphicsContextWithCGContext:backing flipped:YES]];
    NSRect bounds = [self paintShape:shape];
    [NSGraphicsContext restoreGraphicsState];
    return bounds;
}

- (void)updateBacking {
    NSSize size = [self bounds].size;
    CGFloat scale = [self window] ? [[self window] backingScaleFactor] : 1;
    if (!backing || !NSEqualSizes(backingSize, size) || backingScale != scale) {
        if (backing) CGContextRelease(backing);
        CGColorSpaceRef space = CGColorSpaceCreateWithName(kCGColorSpaceSRGB);
        size_t width = (size_t)MAX(ceil(size.width * scale), 1.0);
        size_t height = (size_t)MAX(ceil(size.height * scale), 1.0);
        backing = CGBitmapContextCreate(nullptr, width, height, 8, 0, space, kCGImageAlphaPremultipliedFirst | kCGBitmapByteOrder32Little);
        CGColorSpaceRelease(space);
        if (!backing) return;
        CGContextTranslateCTM(backing, 0, height);
        CGContextScaleCTM(backing, scale, -scale);
        backingSize = size;
        backingScale = scale;
        self.stale = YES;
    }
    if (!self.stale) return;
    CGContextClearRect(backing, CGRectMake(0, 0, size.width, size.height));
    if (self.cppCanvas && self.cppCanvas->shapes) {
        for (const Luwow::Gui::CanvasShape& shape : *self.cppCanvas->shapes) [self paintOnBacking:shape];
    }
    self.stale = NO;
}

// Its bitmap, which Core Graphics draws from its bottom up, so the flipped view is flipped back around it
- (void)drawRect:(NSRect)dirtyRect {
    (void)dirtyRect;
    [self updateBacking];
    if (!backing) return;
    CGImageRef image = CGBitmapContextCreateImage(backing);
    CGContextRef context = [[NSGraphicsContext currentContext] CGContext];
    CGContextSaveGState(context);
    CGContextTranslateCTM(context, 0, backingSize.height);
    CGContextScaleCTM(context, 1, -1);
    CGContextDrawImage(context, CGRectMake(0, 0, backingSize.width, backingSize.height), image);
    CGContextRestoreGState(context);
    CGImageRelease(image);
}

// A 1 point wide outline is drawn on the points' centers, half a point in, so it covers them rather than two halves.
// Returns the part of the view the shape covers.
- (NSRect)paintShape:(const Luwow::Gui::CanvasShape&)shape {
    NSColor* color = [NSColor colorWithSRGBRed:shape.red / 255.0 green:shape.green / 255.0 blue:shape.blue / 255.0 alpha:1];
    NSRect rect = NSMakeRect(shape.x1, shape.y1, shape.x2 - shape.x1, shape.y2 - shape.y1);
    NSRect bounds = NSInsetRect(NSStandardizeRect(rect), -1, -1);
    NSRect clip = NSMakeRect(shape.clipLeft, shape.clipTop, shape.clipRight - shape.clipLeft, shape.clipBottom - shape.clipTop);
    [NSGraphicsContext saveGraphicsState];
    if (shape.clipped) NSRectClip(clip);
    [color set];
    if (shape.kind == Luwow::Gui::CanvasShape::Kind::FilledRect) {
        NSRectFill(rect);
    } else if (shape.kind == Luwow::Gui::CanvasShape::Kind::Rect) {
        [NSBezierPath strokeRect:NSInsetRect(rect, 0.5, 0.5)];
    } else if (shape.kind == Luwow::Gui::CanvasShape::Kind::Line) {
        NSBezierPath* path = [NSBezierPath bezierPath];
        [path setLineWidth:shape.thickness];
        [path moveToPoint:NSMakePoint(shape.x1 + 0.5, shape.y1 + 0.5)];
        [path lineToPoint:NSMakePoint(shape.x2 + 0.5, shape.y2 + 0.5)];
        [path stroke];
        bounds = NSInsetRect(bounds, -shape.thickness, -shape.thickness);
    } else if (shape.kind == Luwow::Gui::CanvasShape::Kind::Image) {
        [self drawImage:*shape.image in:rect];
    } else {
        NSString* text = [NSString stringWithUTF8String:shape.text.c_str()];
        NSFont* font = shape.textSize > 0 ? [NSFont systemFontOfSize:shape.textSize] : self.font ? self.font : [NSFont systemFontOfSize:0];
        NSDictionary* attributes = @{ NSForegroundColorAttributeName: color, NSFontAttributeName: font };
        [text drawAtPoint:NSMakePoint(shape.x1, shape.y1) withAttributes:attributes];
        NSSize size = [text sizeWithAttributes:attributes];
        bounds = NSInsetRect(NSMakeRect(shape.x1, shape.y1, size.width, size.height), -1, -1);
    }
    [NSGraphicsContext restoreGraphicsState];
    return shape.clipped ? NSIntersectionRect(bounds, clip) : bounds;
}

// Core Graphics draws an image from its bottom up, so the flipped view is flipped back around it
- (void)drawImage:(const Luwow::Gui::CanvasImage&)image in:(NSRect)rect {
    CGColorSpaceRef space = CGColorSpaceCreateWithName(kCGColorSpaceSRGB);
    CGDataProviderRef provider = CGDataProviderCreateWithData(nullptr, image.pixels.data(), image.pixels.size(), nullptr);
    CGImageRef drawn = CGImageCreate(image.width, image.height, 8, 32, image.width * 4, space,
        kCGImageAlphaPremultipliedFirst | kCGBitmapByteOrder32Little, provider, nullptr, false, kCGRenderingIntentDefault);
    CGContextRef context = [[NSGraphicsContext currentContext] CGContext];
    CGContextSaveGState(context);
    CGContextTranslateCTM(context, rect.origin.x, rect.origin.y + rect.size.height);
    CGContextScaleCTM(context, 1, -1);
    CGContextDrawImage(context, CGRectMake(0, 0, rect.size.width, rect.size.height), drawn);
    CGContextRestoreGState(context);
    CGImageRelease(drawn);
    CGDataProviderRelease(provider);
    CGColorSpaceRelease(space);
}

- (BOOL)acceptsFirstMouse:(NSEvent*)event {
    (void)event;
    return YES;
}

// From the view's top left. A tablet's pen gives its pressure, from 0 to 1, and its rotation in degrees, which a mouse
// doesn't.
- (void)report:(NSEvent*)event phase:(PointerPhase)phase button:(PointerData::source)button {
    if (!self.cppCanvas) return;
    NSPoint point = [self convertPoint:[event locationInWindow] fromView:nil];
    PointerData pointer = { .src = button, .pos = { .x = (int)point.x, .y = (int)point.y } };
    if ([event subtype] == NSEventSubtypeTabletPoint) {
        pointer.pressure = std::clamp((float)[event pressure], 0.0f, 1.0f);
        pointer.angle = (((int)std::lround([event rotation])) % 360 + 360) % 360;
    }
    self.cppCanvas->pointer(phase, pointer);
}

- (void)mouseDown:(NSEvent*)event { [self report:event phase:PointerPhase::Down button:PointerData::Button1]; }
- (void)mouseUp:(NSEvent*)event { [self report:event phase:PointerPhase::Up button:PointerData::Button1]; }
- (void)rightMouseDown:(NSEvent*)event { [self report:event phase:PointerPhase::Down button:PointerData::Button2]; }
- (void)rightMouseUp:(NSEvent*)event { [self report:event phase:PointerPhase::Up button:PointerData::Button2]; }

// With the button held, and Button1 while none is
- (void)mouseMoved:(NSEvent*)event { [self report:event phase:PointerPhase::Move button:PointerData::Button1]; }
- (void)mouseDragged:(NSEvent*)event { [self report:event phase:PointerPhase::Move button:PointerData::Button1]; }
- (void)rightMouseDragged:(NSEvent*)event { [self report:event phase:PointerPhase::Move button:PointerData::Button2]; }

// A trackpad's scrolling goes on after the fingers lift, which isn't the user's input. The deltas are positive to
// the left and up, the other way with natural scrolling, which turns them back to the way the wheel turned.
- (void)scrollWheel:(NSEvent*)event {
    if (!self.cppCanvas || [event momentumPhase] != NSEventPhaseNone) return;
    CGFloat way = [event isDirectionInvertedFromDevice] ? -1 : 1;
    CGFloat left = [event scrollingDeltaX] * way;
    CGFloat up = [event scrollingDeltaY] * way;
    if (left == 0 && up == 0) return;
    self.cppCanvas->wheel((left < 0) - (left > 0), (up > 0) - (up < 0));
}
@end

namespace Luwow::Gui {

Canvas::Canvas(const CanvasDescriptor& descriptor, IControl* parent) {
    window = windowOf(parent);

    NSView* contentView = (__bridge NSView*)contentViewOf(parent);
    if (!contentView) {
        throw std::runtime_error("Parent window has no content view");
    }

    @autoreleasepool {
        NSRect frame = NSMakeRect(descriptor.Left, descriptor.Top, descriptor.Width, descriptor.Height);
        LuwowCanvasView* view = [[LuwowCanvasView alloc] initWithFrame:frame];
        view.cppCanvas = this;
        // Follows the view's bounds as it's moved and resized
        NSTrackingAreaOptions tracking = NSTrackingMouseMoved | NSTrackingActiveInKeyWindow | NSTrackingInVisibleRect;
        [view addTrackingArea:[[NSTrackingArea alloc] initWithRect:NSZeroRect options:tracking owner:view userInfo:nil]];
        [contentView addSubview:view];
        nativeView = (__bridge_retained void*)view;
    }
}

Canvas::~Canvas() {
    @autoreleasepool {
        if (!nativeView) return;
        LuwowCanvasView* view = (__bridge_transfer LuwowCanvasView*)nativeView;
        nativeView = nullptr;
        view.cppCanvas = nullptr;
        [view removeFromSuperview];
    }
}

void Canvas::setBounds(int left, int top, int width, int height) {
    [(__bridge NSView*)nativeView setFrame:NSMakeRect(left, top, width, height)];
}

void Canvas::redraw() {
    [(__bridge LuwowCanvasView*)nativeView redraw];
}

void Canvas::drawShape(const CanvasShape& shape) {
    [(__bridge LuwowCanvasView*)nativeView drawShape:shape];
}

} // namespace Luwow::Gui
