#include <iostream>
#include <windows.h>
#include <stdio.h>


BYTE GetWindowAlpha(HWND hWnd) {
	COLORREF crKey;
	BYTE bAlpha;
	DWORD dwFlags;

	if (GetLayeredWindowAttributes(hWnd, &crKey, &bAlpha, &dwFlags)) {
		if (dwFlags & LWA_ALPHA) {
			return bAlpha;  // 返回Alpha值，范围0-255
		}
	}
	return 255;  // 默认完全不透明
}
int main() {
	while (1) {
		HWND hwnd = GetForegroundWindow();
		if(hwnd) {
			SetWindowLong(hwnd, GWL_EXSTYLE, GetWindowLong(hwnd, GWL_EXSTYLE) | WS_EX_LAYERED); // 开启透明功能
			SetLayeredWindowAttributes(hwnd, RGB(0, 0, 0), std::max(0, GetWindowAlpha(hwnd) - 1), LWA_ALPHA); // 半透明
		} else {
			printf("no hwnd\n");
		}
	}
	return 0;
}

