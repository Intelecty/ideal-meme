// Nova Messenger: оболочка на C++ (Win32 + WebView2).
// Мессенджер (HTML/JS) открывается внутри обычного окна Windows.

#include <windows.h>
#include <shlobj.h>
#include <string>
#include <wrl.h>
#include <wil/com.h>
#include "WebView2.h"

using namespace Microsoft::WRL;

// Адрес мессенджера на GitHub Pages. Если ссылка другая, поменяй здесь.
static const wchar_t kAppUrl[]   = L"https://intelecty.github.io/ideal-meme/";
static const wchar_t kWndClass[] = L"NovaMessengerWindow";

static wil::com_ptr<ICoreWebView2Controller> g_controller;
static wil::com_ptr<ICoreWebView2>           g_webview;

// Папка для данных (localStorage, сессия входа): %LOCALAPPDATA%\NovaMessenger
static std::wstring UserDataDir() {
    std::wstring dir;
    PWSTR path = nullptr;
    if (SUCCEEDED(SHGetKnownFolderPath(FOLDERID_LocalAppData, 0, nullptr, &path))) {
        dir = path;
        dir += L"\\NovaMessenger";
    }
    CoTaskMemFree(path);
    return dir;
}

static void ResizeWebView(HWND hwnd) {
    if (!g_controller) return;
    RECT rc;
    GetClientRect(hwnd, &rc);
    g_controller->put_Bounds(rc);
}

static LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
    case WM_SIZE:
        ResizeWebView(hwnd);
        return 0;
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

int WINAPI wWinMain(HINSTANCE hInst, HINSTANCE, PWSTR, int nCmdShow) {
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);

    WNDCLASSEXW wc{};
    wc.cbSize        = sizeof(wc);
    wc.lpfnWndProc   = WndProc;
    wc.hInstance     = hInst;
    wc.hCursor       = LoadCursor(nullptr, IDC_ARROW);
    wc.hbrBackground = CreateSolidBrush(RGB(0x4b, 0x2f, 0xc0));
    wc.lpszClassName = kWndClass;
    RegisterClassExW(&wc);

    HWND hwnd = CreateWindowExW(
        0, kWndClass, L"Nova Messenger", WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT, 1100, 760,
        nullptr, nullptr, hInst, nullptr);
    ShowWindow(hwnd, nCmdShow);
    UpdateWindow(hwnd);

    std::wstring dataDir = UserDataDir();

    CreateCoreWebView2EnvironmentWithOptions(
        nullptr, dataDir.c_str(), nullptr,
        Callback<ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandler>(
            [hwnd](HRESULT hr, ICoreWebView2Environment* env) -> HRESULT {
                if (FAILED(hr) || !env) {
                    MessageBoxW(hwnd,
                        L"Не найден WebView2 Runtime. Установите его: microsoft.com/edge/webview2",
                        L"Nova Messenger", MB_ICONERROR);
                    return hr;
                }
                env->CreateCoreWebView2Controller(
                    hwnd,
                    Callback<ICoreWebView2CreateCoreWebView2ControllerCompletedHandler>(
                        [hwnd](HRESULT hr2, ICoreWebView2Controller* ctl) -> HRESULT {
                            if (FAILED(hr2) || !ctl) return hr2;
                            g_controller = ctl;
                            g_controller->get_CoreWebView2(&g_webview);

                            wil::com_ptr<ICoreWebView2Settings> st;
                            g_webview->get_Settings(&st);
                            st->put_AreDevToolsEnabled(FALSE);
                            st->put_IsStatusBarEnabled(FALSE);

                            ResizeWebView(hwnd);
                            g_webview->Navigate(kAppUrl);
                            return S_OK;
                        }).Get());
                return S_OK;
            }).Get());

    MSG m;
    while (GetMessageW(&m, nullptr, 0, 0)) {
        TranslateMessage(&m);
        DispatchMessageW(&m);
    }
    return static_cast<int>(m.wParam);
}
