#import <Cocoa/Cocoa.h>

#include "ListView.h"
#include "Window.h"
#include <stdexcept>

// An item of the outline, with the items under it
@interface LuwowListNode : NSObject
@property (nonatomic, copy) NSString* text;
@property (nonatomic, strong) NSArray<LuwowListNode*>* children;
@end

@implementation LuwowListNode
@end

// The outline's items, and what it tells of the user's selection
@interface LuwowListSource : NSObject <NSOutlineViewDataSource, NSOutlineViewDelegate>
@property (nonatomic, strong) NSArray<LuwowListNode*>* roots;
@property (nonatomic, assign) Luwow::Gui::ListView* cppList;
@end

@implementation LuwowListSource
- (NSArray<LuwowListNode*>*)childrenOf:(id)item {
    return item ? ((LuwowListNode*)item).children : self.roots;
}

- (NSInteger)outlineView:(NSOutlineView*)outlineView numberOfChildrenOfItem:(id)item {
    (void)outlineView;
    return (NSInteger)[[self childrenOf:item] count];
}

- (id)outlineView:(NSOutlineView*)outlineView child:(NSInteger)index ofItem:(id)item {
    (void)outlineView;
    return [self childrenOf:item][(NSUInteger)index];
}

- (BOOL)outlineView:(NSOutlineView*)outlineView isItemExpandable:(id)item {
    (void)outlineView;
    return [((LuwowListNode*)item).children count] > 0;
}

- (id)outlineView:(NSOutlineView*)outlineView objectValueForTableColumn:(NSTableColumn*)tableColumn byItem:(id)item {
    (void)outlineView;
    (void)tableColumn;
    return ((LuwowListNode*)item).text;
}

- (BOOL)outlineView:(NSOutlineView*)outlineView shouldEditTableColumn:(NSTableColumn*)tableColumn item:(id)item {
    (void)outlineView;
    (void)tableColumn;
    (void)item;
    return NO;
}

- (void)outlineViewSelectionDidChange:(NSNotification*)notification {
    (void)notification;
    if (self.cppList) self.cppList->selectionDidChange();
}
@end

namespace Luwow::Gui {

namespace {

NSArray<LuwowListNode*>* makeNodes(const std::vector<ListItem>& items) {
    NSMutableArray<LuwowListNode*>* nodes = [NSMutableArray arrayWithCapacity:items.size()];
    for (const ListItem& item : items) {
        LuwowListNode* node = [[LuwowListNode alloc] init];
        node.text = [NSString stringWithUTF8String:item.Text.c_str()];
        node.children = makeNodes(item.Children);
        [nodes addObject:node];
    }
    return nodes;
}

} // namespace

std::shared_ptr<ControlNode::ListView> ControlNode::ListView::create() {
    return std::make_shared<Gui::ListView>();
}

void ListView::createNative(Control* parent, size_t position) {
    (void)position;
    NSView* contentView = (__bridge NSView*)contentViewOf(*parent);
    if (!contentView) {
        throw std::runtime_error("Parent window has no content view");
    }

    @autoreleasepool {
        NSRect frame = NSMakeRect(properties.Left, properties.Top, properties.Width, properties.Height);
        NSScrollView* scroll = [[NSScrollView alloc] initWithFrame:frame];
        [scroll setHasVerticalScroller:YES];
        [scroll setHasHorizontalScroller:NO];
        [scroll setAutohidesScrollers:YES];
        [scroll setBorderType:NSBezelBorder];

        NSOutlineView* outline = [[NSOutlineView alloc] initWithFrame:[[scroll contentView] bounds]];
        NSTableColumn* column = [[NSTableColumn alloc] initWithIdentifier:@"Text"];
        [column setResizingMask:NSTableColumnAutoresizingMask];
        [outline addTableColumn:column];
        [outline setOutlineTableColumn:column];
        [outline setHeaderView:nil];
        [outline setColumnAutoresizingStyle:NSTableViewUniformColumnAutoresizingStyle];
        [outline setAllowsEmptySelection:YES];
        [outline setAllowsMultipleSelection:NO];

        LuwowListSource* source = [[LuwowListSource alloc] init];
        source.roots = @[];
        source.cppList = this;
        [outline setDataSource:source];
        [outline setDelegate:source];

        [scroll setDocumentView:outline];
        [contentView addSubview:scroll];
        [outline sizeLastColumnToFit];

        nativeScroll = (__bridge_retained void*)scroll;
        nativeOutline = (__bridge_retained void*)outline;
        nativeSource = (__bridge_retained void*)source;
    }
    setItems(properties.Items);
    std::vector<int> path = properties.SelectedIndex;
    for (int& index : path) --index;
    setSelected(path);
}

void ListView::destroyNative() {
    @autoreleasepool {
        if (nativeOutline) {
            NSOutlineView* outline = (__bridge NSOutlineView*)nativeOutline;
            [outline setDelegate:nil];
            [outline setDataSource:nil];
        }
        if (nativeScroll) {
            [(__bridge NSScrollView*)nativeScroll removeFromSuperview];
        }
        if (nativeSource) {
            LuwowListSource* source = (__bridge_transfer LuwowListSource*)nativeSource;
            nativeSource = nullptr;
            source.cppList = nullptr;
        }
        if (nativeOutline) {
            id outline = (__bridge_transfer id)nativeOutline;
            nativeOutline = nullptr;
            (void)outline;
        }
        if (nativeScroll) {
            id scroll = (__bridge_transfer id)nativeScroll;
            nativeScroll = nullptr;
            (void)scroll;
        }
    }
}

void ListView::setItems(const std::vector<ListItem>& items) {
    @autoreleasepool {
        updating = true;
        ((__bridge LuwowListSource*)nativeSource).roots = makeNodes(items);
        [(__bridge NSOutlineView*)nativeOutline reloadData];
        updating = false;
    }
}

void ListView::setSelected(const std::vector<int>& path) {
    NSOutlineView* outline = (__bridge NSOutlineView*)nativeOutline;
    LuwowListSource* source = (__bridge LuwowListSource*)nativeSource;
    LuwowListNode* node = nil;
    NSArray<LuwowListNode*>* level = source.roots;
    for (size_t i = 0; i < path.size(); ++i) {
        if (path[i] < 0 || path[i] >= (int)[level count]) {
            node = nil;
            break;
        }
        // The items above it are expanded, so it has a row
        if (node) [outline expandItem:node];
        node = level[(NSUInteger)path[i]];
        level = node.children;
    }
    updating = true;
    NSInteger row = node ? [outline rowForItem:node] : -1;
    if (row < 0) {
        [outline deselectAll:nil];
    } else {
        [outline selectRowIndexes:[NSIndexSet indexSetWithIndex:(NSUInteger)row] byExtendingSelection:NO];
        [outline scrollRowToVisible:row];
    }
    updating = false;
}

std::vector<int> ListView::getSelected() const {
    NSOutlineView* outline = (__bridge NSOutlineView*)nativeOutline;
    LuwowListSource* source = (__bridge LuwowListSource*)nativeSource;
    std::vector<int> path;
    NSInteger row = [outline selectedRow];
    if (row < 0) return path;
    for (id item = [outline itemAtRow:row]; item; item = [outline parentForItem:item]) {
        id parent = [outline parentForItem:item];
        NSArray<LuwowListNode*>* siblings = parent ? ((LuwowListNode*)parent).children : source.roots;
        path.insert(path.begin(), (int)[siblings indexOfObjectIdenticalTo:item]);
    }
    return path;
}

void ListView::setBounds(int left, int top, int width, int height) {
    NSScrollView* scroll = (__bridge NSScrollView*)nativeScroll;
    [scroll setFrame:NSMakeRect(left, top, width, height)];
}

} // namespace Luwow::Gui
