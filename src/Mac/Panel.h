#pragma once

#include "ControlNodes/Panel.h"

#ifdef __OBJC__
#import <Cocoa/Cocoa.h>

// A panel's view, which its controls are subviews of, over a box drawing its border and title
@interface LuwowPanelView : NSView
@property (nonatomic, strong) NSBox* box;
@end
#endif
