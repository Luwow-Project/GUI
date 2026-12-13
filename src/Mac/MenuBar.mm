#import <Cocoa/Cocoa.h>

#include "MenuBar.h"
#include "Menu.h"
#include "Window.h"

namespace Luwow::Gui {

namespace {

NSMenu* newMainMenu() {
    NSMenu* mainMenu = [[NSMenu alloc] initWithTitle:@""];
    NSMenuItem* appMenuItem = [[NSMenuItem alloc] init];
    NSMenu* appMenu = [[NSMenu alloc] initWithTitle:@""];
    NSString* appName = [[NSProcessInfo processInfo] processName];
    NSMenuItem* quitItem = [[NSMenuItem alloc]
        initWithTitle:[NSString stringWithFormat:@"Quit %@", appName]
               action:@selector(terminate:)
        keyEquivalent:@"q"];
    [appMenu addItem:quitItem];
    [appMenuItem setSubmenu:appMenu];
    [mainMenu addItem:appMenuItem];
    return mainMenu;
}

} // namespace

void* defaultMainMenu() {
    static void* mainMenu = [] {
        @autoreleasepool {
            return (__bridge_retained void*)newMainMenu();
        }
    }();
    return mainMenu;
}

// Its parent is its window
void MenuBar::createNative(Control* parent, size_t position) {
    (void)position;
    window = static_cast<Window*>(parent);
    @autoreleasepool {
        nativeMainMenu = (__bridge_retained void*)newMainMenu();
    }
    setMenu(*window, nativeMainMenu);
}

// The menu bar shows another menu before this one is released
void MenuBar::destroyNative() {
    @autoreleasepool {
        if (window->nativeMenu == nativeMainMenu) setMenu(*window, nullptr);
        id menu = (__bridge_transfer id)nativeMainMenu;
        nativeMainMenu = nullptr;
        (void)menu;
    }
}

void* MenuBar::getNativeHandle() const {
    return nativeMainMenu;
}

// The application menu comes first, so the bar's menus start after it
void insertMenu(MenuBar& bar, size_t index, Menu& menu) {
    NSMenu* mainMenu = (__bridge NSMenu*)bar.nativeMainMenu;
    NSMenuItem* topItem = (__bridge NSMenuItem*)menu.nativeTopItem;
    [mainMenu insertItem:topItem atIndex:(NSInteger)index + 1];
}

} // namespace Luwow::Gui
