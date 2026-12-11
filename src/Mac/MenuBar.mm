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

std::shared_ptr<ControlNode::MenuBar> ControlNode::MenuBar::create() {
    return std::make_shared<Gui::MenuBar>();
}

// Its parent is its window
void MenuBar::createNative(Control* parent, size_t position) {
    (void)position;
    window = static_cast<Window*>(parent);
    @autoreleasepool {
        nativeMainMenu = (__bridge_retained void*)newMainMenu();
    }
    window->setMenu(nativeMainMenu);
}

// The menu bar shows another menu before this one is released
void MenuBar::destroyNative() {
    @autoreleasepool {
        if (window->getMenu() == nativeMainMenu) window->setMenu(nullptr);
        id menu = (__bridge_transfer id)nativeMainMenu;
        nativeMainMenu = nullptr;
        (void)menu;
    }
}

// The application menu comes first, so the bar's menus start after it
void MenuBar::insertMenu(size_t index, Menu& menu) {
    NSMenu* mainMenu = (__bridge NSMenu*)nativeMainMenu;
    NSMenuItem* topItem = (__bridge NSMenuItem*)menu.getNativeTopItem();
    [mainMenu insertItem:topItem atIndex:(NSInteger)index + 1];
}

} // namespace Luwow::Gui
