#include "GuiModule.h"
#include "Window.h"
#include "ControlNodes/Control.h"

#include <windows.h>
#include <commctrl.h>
#include <map>

namespace Luwow::Gui {

namespace {

// The main thread's hidden window, which other threads post their gui calls to
constexpr UINT WM_LUWOW_GUI_CALL = WM_APP + 0x4F;
HWND dispatcherWindow = NULL;

LRESULT CALLBACK DispatcherProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam) {
    if (message == WM_LUWOW_GUI_CALL) {
        auto* call = reinterpret_cast<std::shared_ptr<MainThreadCall>*>(lParam);
        (*call)->run();
        delete call;
        return 0;
    }
    return DefWindowProc(hWnd, message, wParam, lParam);
}

Window* GetWindow(HWND hWnd) {
    return (Window*)GetWindowLongPtr(hWnd, GWLP_USERDATA);
}

bool isLabel(HWND control) {
    char className[8] = {};
    GetClassNameA(control, className, sizeof className);
    return lstrcmpiA(className, "Static") == 0;
}

LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam) {
    switch (message) {
        case WM_DESTROY:
        {
            if (Window* window = GetWindow(hWnd)) destroyed(*window);
            break;
        }
        case WM_MOVE:
        case WM_SIZE:
        {
            Window* window = GetWindow(hWnd);
            if (window && !IsIconic(hWnd)) window->boundsChanged();
            break;
        }
        // A control's notification, or a menu item's command. An edit control made with text reports the change
        // before it's made, which its control passes over.
        case WM_COMMAND:
        {
            if (Window* window = GetWindow(hWnd)) window->notify(LOWORD(wParam), HIWORD(wParam));
            break;
        }
        case WM_CTLCOLORSTATIC: // Make the label backgrounds transparent
        {
            if (!isLabel((HWND)lParam)) break;
            SetBkMode((HDC)wParam, TRANSPARENT);
            if (GetPropW((HWND)lParam, DisabledLabelProperty)) SetTextColor((HDC)wParam, GetSysColor(COLOR_GRAYTEXT));
            return (LRESULT)GetStockObject(NULL_BRUSH);
        }
        case WM_NOTIFY:
        {
            auto* header = reinterpret_cast<NMHDR*>(lParam);
            if (Window* window = GetWindow(hWnd)) window->notify((uint16_t)header->idFrom, header->code);
            break;
        }
    }
    return DefWindowProc(hWnd, message, wParam, lParam);
}

} // namespace

void setNativeVisible(void* handle, bool visible) {
    if (handle) ShowWindow((HWND)handle, visible ? SW_SHOWNA : SW_HIDE);
}

const wchar_t* const DisabledLabelProperty = L"LuwowDisabledLabel";
const wchar_t* const TextSizeProperty = L"LuwowTextSize";

void destroyControl(HWND control) {
    RemovePropW(control, DisabledLabelProperty);
    RemovePropW(control, TextSizeProperty);
    DestroyWindow(control);
}

void setNativeEnabled(void* handle, bool enabled) {
    if (!handle) return;
    HWND control = (HWND)handle;
    if (isLabel(control)) {
        if (enabled) RemovePropW(control, DisabledLabelProperty);
        else SetPropW(control, DisabledLabelProperty, (HANDLE)1);
        RECT rect = {};
        GetClientRect(control, &rect);
        redrawBehind(control, rect);
        return;
    }
    EnableWindow(control, enabled);
}

HFONT messageFont(int size) {
    static std::map<int, HFONT> fonts;
    if (size <= 0) return NULL;
    HFONT& font = fonts[size];
    if (!font) {
        NONCLIENTMETRICSA metrics = {};
        metrics.cbSize = sizeof(metrics);
        SystemParametersInfoA(SPI_GETNONCLIENTMETRICS, sizeof(metrics), &metrics, 0);
        metrics.lfMessageFont.lfHeight = -size;
        font = CreateFontIndirectA(&metrics.lfMessageFont);
    }
    return font;
}

void setNativeTextSize(void* handle, int size) {
    if (!handle) return;
    HWND control = (HWND)handle;
    if (size > 0) SetPropW(control, TextSizeProperty, (HANDLE)1);
    else RemovePropW(control, TextSizeProperty);
    SendMessage(control, WM_SETFONT, (WPARAM)messageFont(size), TRUE);
}

void setNativeStacking(const std::vector<void*>& handles) {
    for (size_t i = 1; i < handles.size(); ++i) {
        HWND front = (HWND)handles[i - 1];
        HWND behind = (HWND)handles[i];
        if (::GetWindow(behind, GW_HWNDPREV) != front) {
            SetWindowPos(behind, front, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
        }
    }
}

void redrawBehind(HWND control, RECT area) {
    HWND hParent = GetParent(control);
    MapWindowPoints(control, hParent, (POINT*)&area, 2);
    RedrawWindow(hParent, &area, NULL, RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN | RDW_UPDATENOW);
}

namespace {

// Runs the handler its data points to after each WM_SIZE, which may destroy the window, so it runs from a copy. The
// handler goes with the window.
LRESULT CALLBACK SizeWatch(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam, UINT_PTR id, DWORD_PTR data) {
    auto* resized = reinterpret_cast<std::function<void()>*>(data);
    if (message == WM_NCDESTROY) {
        RemoveWindowSubclass(hWnd, SizeWatch, id);
        delete resized;
        return DefSubclassProc(hWnd, message, wParam, lParam);
    }
    LRESULT result = DefSubclassProc(hWnd, message, wParam, lParam);
    if (message == WM_SIZE) {
        std::function<void()> handler = *resized;
        handler();
    }
    return result;
}

} // namespace

void watchNativeSize(void* handle, std::function<void()> resized) {
    auto* data = new std::function<void()>(std::move(resized));
    if (!SetWindowSubclass((HWND)handle, SizeWatch, 0, (DWORD_PTR)data)) delete data;
}

void setNativeBounds(void* handle, int left, int top, int width, int height) {
    MoveWindow((HWND)handle, left, top, width, height, TRUE);
}

void getNativeSize(void* handle, int& width, int& height) {
    RECT rect = {};
    GetWindowRect((HWND)handle, &rect);
    width = rect.right - rect.left;
    height = rect.bottom - rect.top;
}

void quitMainLoop() {
    PostQuitMessage(0);
}

void GuiModule::startPlatform() {
    WNDCLASSEXA wcex;
    wcex.cbSize = sizeof(WNDCLASSEXA);
    wcex.style = 0;
    wcex.lpfnWndProc = WndProc;
    wcex.cbClsExtra = 0;
    wcex.cbWndExtra = 0;
    wcex.hInstance = GetModuleHandle(NULL);
    wcex.hIcon = LoadIcon(NULL, IDI_APPLICATION);
    wcex.hCursor = LoadCursor(NULL, IDC_ARROW);
    wcex.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wcex.lpszMenuName = NULL;
    wcex.lpszClassName = "LuwowWindow";
    wcex.hIconSm = LoadIcon(NULL, IDI_APPLICATION);
    RegisterClassExA(&wcex);

    WNDCLASSEXA dispatcher = {};
    dispatcher.cbSize = sizeof(WNDCLASSEXA);
    dispatcher.lpfnWndProc = DispatcherProc;
    dispatcher.hInstance = GetModuleHandle(NULL);
    dispatcher.lpszClassName = "LuwowGuiDispatcher";
    RegisterClassExA(&dispatcher);
    dispatcherWindow = CreateWindowExA(0, "LuwowGuiDispatcher", "", 0, 0, 0, 0, 0, HWND_MESSAGE, NULL, GetModuleHandle(NULL), NULL);
}

bool GuiModule::post(const std::shared_ptr<MainThreadCall>& call) {
    if (!dispatcherWindow) return false;
    auto* message = new std::shared_ptr<MainThreadCall>(call);
    if (!PostMessage(dispatcherWindow, WM_LUWOW_GUI_CALL, 0, reinterpret_cast<LPARAM>(message))) {
        delete message;
        return false;
    }
    return true;
}

void GuiModule::runEvents(int milliseconds) {
    MsgWaitForMultipleObjectsEx(0, nullptr, (DWORD)milliseconds, QS_ALLINPUT, MWMO_INPUTAVAILABLE);
    MSG msg = {};
    while (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE)) {
        // Left for the main loop, which it ends
        if (msg.message == WM_QUIT) {
            PostQuitMessage((int)msg.wParam);
            break;
        }
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
}

void GuiModule::runLoop() {
    MSG msg = {};
    while (GetMessage(&msg, NULL, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
}

} // namespace Luwow::Gui
