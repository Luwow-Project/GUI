#include "GuiModule.h"
#include "Window.h"
#include "ListView.h"
#include "ControlNodes/Control.h"

#include <windows.h>
#include <commctrl.h>
#include <wincodec.h>
#include <wrl/client.h>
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

LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam) {
    switch (message) {
        case WM_DESTROY:
        {
            if (Window* window = GetWindow(hWnd)) window->destroyed();
            break;
        }
        case WM_MOVE:
        case WM_SIZE:
        {
            Window* window = GetWindow(hWnd);
            if (window && !IsIconic(hWnd)) window->boundsChanged();
            break;
        }
        case WM_COMMAND:
        {
            Window* window = GetWindow(hWnd);
            if (!window) break;
            WORD notification = HIWORD(wParam);
            uint16_t commandId = LOWORD(wParam);
            IControl* control = window->getControl(commandId);
            if (!control) break;
            if (auto* command = dynamic_cast<ICommandControl*>(control)) {
                if (notification == BN_CLICKED && command->onCommand) command->onCommand();
            }
            // An edit control made with text reports the change before its handler is set
            else if (auto* text = dynamic_cast<ITextEditorControl*>(control)) {
                if (notification == EN_CHANGE && text->onTextChanged) text->onTextChanged();
                else if ((notification == EN_VSCROLL || notification == EN_HSCROLL) && text->onScrolled) text->onScrolled();
                else if (notification == EN_KILLFOCUS) {
                    if (auto* textBox = dynamic_cast<ITextBox*>(text)) textBox->committed(false);
                }
            }
            else if (auto* dropdown = dynamic_cast<IDropdown*>(control)) {
                if (notification == CBN_SELCHANGE && dropdown->onSelectionChanged) dropdown->onSelectionChanged();
            }

            break;
        }
        case WM_CTLCOLORSTATIC: // Make the label backgrounds transparent
        {
            char className[8] = {};
            GetClassNameA((HWND)lParam, className, sizeof className);
            if (lstrcmpiA(className, "Static") != 0) break;
            SetBkMode((HDC)wParam, TRANSPARENT);
            return (LRESULT)GetStockObject(NULL_BRUSH);
        }
        case WM_NOTIFY:
        {
            Window* window = GetWindow(hWnd);
            auto* header = reinterpret_cast<NMHDR*>(lParam);
            if (!window || (header->code != TVN_SELCHANGEDA && header->code != TVN_SELCHANGEDW)) break;
            if (auto* list = dynamic_cast<ListView*>(window->getControl((uint16_t)header->idFrom))) list->selectionChanged();
            break;
        }
    }
    return DefWindowProc(hWnd, message, wParam, lParam);
}

} // namespace

void setNativeVisible(void* handle, bool visible) {
    if (handle) ShowWindow((HWND)handle, visible ? SW_SHOWNA : SW_HIDE);
}

void setNativeEnabled(void* handle, bool enabled) {
    if (handle) EnableWindow((HWND)handle, enabled);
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
    if (handle) SendMessage((HWND)handle, WM_SETFONT, (WPARAM)messageFont(size), TRUE);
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

// Decoded by WIC, which reads PNG, JPEG, BMP, GIF and TIFF files
bool decodeImage(const void* data, size_t size, CanvasImage& image) {
    using Microsoft::WRL::ComPtr;
    if (size == 0 || size > MAXDWORD) return false;
    HRESULT initialized = CoInitializeEx(NULL, COINIT_APARTMENTTHREADED);
    bool decoded = false;
    {
        ComPtr<IWICImagingFactory> factory;
        ComPtr<IWICStream> stream;
        ComPtr<IWICBitmapDecoder> decoder;
        ComPtr<IWICBitmapFrameDecode> frame;
        ComPtr<IWICFormatConverter> converter;
        UINT width = 0;
        UINT height = 0;
        decoded = SUCCEEDED(CoCreateInstance(CLSID_WICImagingFactory, NULL, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&factory)))
            && SUCCEEDED(factory->CreateStream(&stream))
            && SUCCEEDED(stream->InitializeFromMemory((BYTE*)data, (DWORD)size))
            && SUCCEEDED(factory->CreateDecoderFromStream(stream.Get(), NULL, WICDecodeMetadataCacheOnDemand, &decoder))
            && SUCCEEDED(decoder->GetFrame(0, &frame))
            && SUCCEEDED(factory->CreateFormatConverter(&converter))
            && SUCCEEDED(converter->Initialize(frame.Get(), GUID_WICPixelFormat32bppPBGRA, WICBitmapDitherTypeNone, NULL, 0, WICBitmapPaletteTypeCustom))
            && SUCCEEDED(converter->GetSize(&width, &height))
            && width > 0 && height > 0 && (UINT64)width * height * 4 <= MAXDWORD;
        if (decoded) {
            image.width = (int)width;
            image.height = (int)height;
            image.pixels.resize((size_t)width * height * 4);
            decoded = SUCCEEDED(converter->CopyPixels(NULL, width * 4, (UINT)image.pixels.size(), image.pixels.data()));
        }
    }
    // Left initialized when it already was some other way
    if (SUCCEEDED(initialized)) CoUninitialize();
    return decoded;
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
