#import <Cocoa/Cocoa.h>

#include "Menu.h"
#include "MenuBar.h"
#include "Mnemonic.h"
#include <string>

namespace Luwow::Gui {

void Menu::createNative(Control* parent, size_t position) {
    @autoreleasepool {
        NSString* title = [NSString stringWithUTF8String:stripMnemonic(properties.Title).c_str()];
        NSMenu* submenu = [[NSMenu alloc] initWithTitle:title];
        NSMenuItem* topItem = [[NSMenuItem alloc] init];
        [topItem setTitle:title];
        [topItem setSubmenu:submenu];

        nativeSubmenu = (__bridge_retained void*)submenu;
        nativeTopItem = (__bridge_retained void*)topItem;
    }
    insertMenu(*static_cast<MenuBar*>(parent), position, *this);
}

void Menu::destroyNative() {
    @autoreleasepool {
        if (nativeTopItem) {
            NSMenuItem* topItem = (__bridge NSMenuItem*)nativeTopItem;
            if ([topItem menu]) {
                [[topItem menu] removeItem:topItem];
            }
            id released = (__bridge_transfer id)nativeTopItem;
            nativeTopItem = nullptr;
            (void)released;
        }
        if (nativeSubmenu) {
            id released = (__bridge_transfer id)nativeSubmenu;
            nativeSubmenu = nullptr;
            (void)released;
        }
    }
}

void* Menu::getNativeHandle() const {
    return nativeSubmenu;
}

void Menu::setTitle(const std::string& title) {
    NSString* text = [NSString stringWithUTF8String:stripMnemonic(title).c_str()];
    [(__bridge NSMenu*)nativeSubmenu setTitle:text];
    [(__bridge NSMenuItem*)nativeTopItem setTitle:text];
}

void insertItem(Menu& menu, size_t index, MenuItem& item) {
    NSMenu* submenu = (__bridge NSMenu*)menu.nativeSubmenu;
    NSMenuItem* nativeItem = (__bridge NSMenuItem*)item.nativeMenuItem;
    [submenu insertItem:nativeItem atIndex:(NSInteger)index];
}

} // namespace Luwow::Gui
