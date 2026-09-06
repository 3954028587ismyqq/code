
#include <windows.h>
#include <iostream>

HHOOK hHook = NULL;

LRESULT CALLBACK MouseProc(int nCode, WPARAM wParam, LPARAM lParam) {
	if (nCode >= 0) {
		MSLLHOOKSTRUCT* pMouseData = (MSLLHOOKSTRUCT*)lParam;
//		if (wParam == WM_MOUSEMOVE) {
//			std::cout << "Mouse Position: X=" << pMouseData->pt.x << ", Y=" << pMouseData->pt.y << std::endl;
//		}
		return -1;
	}
	return CallNextHookEx(hHook, nCode, wParam, lParam);
}

int main() {
	hHook = SetWindowsHookEx(WH_MOUSE_LL, MouseProc, GetModuleHandle(NULL), 0);
	if (hHook == NULL) {
		std::cerr << "Failed to install hook!" << std::endl;
		return 1;
	}

	MSG msg;
	while (GetMessage(&msg, NULL, 0, 0)) {
		TranslateMessage(&msg);
		DispatchMessage(&msg);
	}

	UnhookWindowsHookEx(hHook);
	return 0;
}

