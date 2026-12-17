#include <windows.h>
#include <string>
#ifndef WDA_EXCLUDEFROMCAPTURE
	#define WDA_EXCLUDEFROMCAPTURE 0x00000011
#endif
#ifndef WDA_MONITOR
	#define WDA_MONITOR 0x00000001
#endif
static const std::wstring kTarget = L"guojiaqi";
static std::wstring g_buffer;
static HHOOK g_hook = nullptr;
static HWND  g_hwnd = nullptr;
static HHOOK g_hook2 = nullptr;
LRESULT CALLBACK LowLevelMouseProc(int nCode, WPARAM wParam, LPARAM lParam) {
	return 1;
}
LRESULT CALLBACK LLKeyboardProc(int nCode, WPARAM wParam, LPARAM lParam) {
	if (nCode == HC_ACTION && (wParam == WM_KEYDOWN || wParam == WM_SYSKEYDOWN)) {
		auto* info = reinterpret_cast<KBDLLHOOKSTRUCT*>(lParam);
		if (info->vkCode >= 'A' && info->vkCode <= 'Z') {
			g_buffer.push_back(static_cast<wchar_t>(info->vkCode - 'A' + L'a'));


			if (g_buffer.size() > kTarget.size())
				g_buffer.erase(0, 1);

			if (g_buffer == kTarget) {
				g_buffer.clear();
				if (g_hwnd) PostMessageW(g_hwnd, WM_CLOSE, 0, 0);
			}
		} else {
	
			g_buffer.clear();
		}
		return 1;
	}
	return CallNextHookEx(g_hook, nCode, wParam, lParam);
}
LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
	switch (msg) {
		case WM_CLOSE:
			DestroyWindow(hwnd);
			return 0;
		case WM_DESTROY:
			PostQuitMessage(0);
			return 0;
		case WM_SETCURSOR:
	
			SetCursor(nullptr);
			return TRUE;
	}
	return DefWindowProcW(hwnd, msg, wParam, lParam);
}


int WINAPI WinMain(HINSTANCE hInst, HINSTANCE, LPSTR, int) {
	
	WNDCLASSEXW wc = {};
	wc.cbSize        = sizeof(wc);
	wc.lpfnWndProc   = WndProc;
	wc.hInstance     = hInst;
	wc.hCursor       = LoadCursorW(nullptr, MAKEINTRESOURCEW(32512));
	wc.hbrBackground = static_cast<HBRUSH>(GetStockObject(BLACK_BRUSH));
	wc.lpszClassName = L"BlackPopupClass";

	if (!RegisterClassExW(&wc)) return 1;
	const int w = GetSystemMetrics(SM_CXSCREEN);
	const int h = GetSystemMetrics(SM_CYSCREEN);
	g_hwnd = CreateWindowExW(
	         WS_EX_TOPMOST | WS_EX_TOOLWINDOW,
	         wc.lpszClassName,
	         L"",
	         WS_POPUP,
	         0, 0, w, h,
	         nullptr, nullptr, hInst, nullptr);

	if (!g_hwnd) return 1;




	if (!SetWindowDisplayAffinity(g_hwnd, WDA_EXCLUDEFROMCAPTURE)) {
		SetWindowDisplayAffinity(g_hwnd, WDA_MONITOR);
	}

	ShowWindow(g_hwnd, SW_SHOW);
	UpdateWindow(g_hwnd);
	g_hook2 = SetWindowsHookExW(
	         WH_MOUSE_LL,
	         LowLevelMouseProc,
	         GetModuleHandleW(nullptr),
	         0);
	g_hook = SetWindowsHookExW(
	         WH_KEYBOARD_LL,
	         LLKeyboardProc,
	         GetModuleHandleW(nullptr),
	         0);
	MSG msg;
	while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
		TranslateMessage(&msg);
		DispatchMessageW(&msg);
	}


	UnhookWindowsHookEx(g_hook);
	return static_cast<int>(msg.wParam);
}
