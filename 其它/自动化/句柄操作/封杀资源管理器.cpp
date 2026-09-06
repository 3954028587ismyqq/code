#include <windows.h>
#include <iostream>
using namespace std;


POINT GetCloseButtonPosition(HWND hWnd) {
	POINT closeButtonPos = {0, 0};
	RECT windowRect;
	GetWindowRect(hWnd, &windowRect);
	int captionHeight = GetSystemMetrics(SM_CYCAPTION);
	int frameWidth = GetSystemMetrics(SM_CXSIZEFRAME);
	int closeButtonSize = GetSystemMetrics(SM_CXSIZE);
	closeButtonPos.x = windowRect.right - frameWidth - closeButtonSize / 2;
	closeButtonPos.y = windowRect.top + frameWidth + captionHeight / 2;
	return closeButtonPos;
}

int main() {
	while (1) {
		HWND hWnd = FindWindow("TaskManagerWindow", nullptr);
		if (hWnd) {
			POINT p;
			GetCursorPos(&p);
			SetWindowPos(hWnd, HWND_TOP, 0, 0, 0, 0, SWP_NOSIZE | SWP_NOMOVE);
			POINT closePos = GetCloseButtonPosition(hWnd);
//			SetCursorPos(closePos.x, closePos.y);
			printf("(%d, %d)\n", closePos.x, closePos.y);
			Sleep(100);
		}
	}
	return 0;
}

