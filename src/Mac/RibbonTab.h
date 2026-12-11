#pragma once

#include "ControlNodes/Ribbon.h"

#ifdef __OBJC__
#import <Cocoa/Cocoa.h>

// A ribbon tab's page, flipped like a window's content view, which its groups are subviews of
@interface LuwowRibbonPageView : NSView
@end
#endif
