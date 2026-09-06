
#include <windows.h>
#include <iostream>
#include <cstdio>
#include <vector>
#include <ctime>
#include <chrono>
#include <thread>
#include <string>
#include <algorithm>
#include <gdiplus.h>
using namespace std;
using namespace Gdiplus;


//LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
//	switch (uMsg) {
//		case WM_PAINT: {
//			PAINTSTRUCT ps;
//			HDC hdc = BeginPaint(hwnd, &ps);
//			Draw(hdc);
//			EndPaint(hwnd, &ps);
//			break;
//		}
//		case WM_DESTROY:
//			PostQuitMessage(0);
//			return 0;
//	}
//	return DefWindowProc(hwnd, uMsg, wParam, lParam);
//}
// 延迟打印函数
void say(const string& s, int wait = 100) {
	for (const char& c : s) {
		if (c == '\b') cout << "\b \b";
		else cout << c;
		this_thread::sleep_for(chrono::milliseconds(wait));
	}
}
//在Windows编程中，如果你想获取一个特定窗口中关闭按钮、最小化按钮和最大化按钮的坐标，你可以使用Win32 API来实现。以下是一个示例代码，演示如何获取这些按钮的位置。这个示例使用了GetWindowRect和GetSystemMetrics函数。

//首先，确保你的项目包含了Windows头文件：

//cpp
//Copy Code
#include <windows.h>
//然后，你可以使用以下函数来获取指定窗口中关闭、最小化和最大化按钮的坐标：

//cpp
//Copy Code
#include <iostream>

void GetButtonCoordinates(HWND hwnd, RECT& closeButtonRect, RECT& minimizeButtonRect, RECT& maximizeButtonRect) {
	// 获取窗口的矩形区域
	GetWindowRect(hwnd, &closeButtonRect);

	// 获取系统的一些指标，用于计算按钮位置
	int borderWidth = GetSystemMetrics(SM_CXSIZEFRAME);
	int captionHeight = GetSystemMetrics(SM_CYCAPTION);
	int iconWidth = GetSystemMetrics(SM_CXSMICON);
	int buttonSize = GetSystemMetrics(SM_CXSIZE);

	// 计算关闭按钮的位置（右上角）
	closeButtonRect.left = closeButtonRect.right - borderWidth - buttonSize;
	closeButtonRect.top = closeButtonRect.top;
	closeButtonRect.right = closeButtonRect.left + buttonSize;
	closeButtonRect.bottom = closeButtonRect.top + captionHeight;

	// 计算最小化按钮的位置（右上角，紧挨关闭按钮）
	minimizeButtonRect = closeButtonRect;
	minimizeButtonRect.left -= buttonSize;
	minimizeButtonRect.right = minimizeButtonRect.left + buttonSize;

	// 计算最大化按钮的位置（右上角，紧挨最小化按钮）
	maximizeButtonRect = minimizeButtonRect;
	maximizeButtonRect.left -= buttonSize;
	maximizeButtonRect.right = maximizeButtonRect.left + buttonSize;
}
HHOOK hhkLowLevelKybd, hHook;
LRESULT CALLBACK KeyboardProc(int nCode, WPARAM wParam, LPARAM lParam) {
	KBDLLHOOKSTRUCT* pKeyInfo = (KBDLLHOOKSTRUCT*)lParam;
	if (nCode >= 0) {
//		cout << 1 << endl;
		PKBDLLHOOKSTRUCT p = (PKBDLLHOOKSTRUCT)lParam;
		if (wParam == WM_KEYDOWN) {
//			std::cout << (char)MapVirtualKey(p->vkCode, MAPVK_VK_TO_CHAR);
			//			std::cout << (char)p->vkCode;
		}
	}
//	return -1;
	return CallNextHookEx(NULL, nCode, wParam, lParam);
}


LRESULT CALLBACK MouseProc(int nCode, WPARAM wParam, LPARAM lParam) {
	MSLLHOOKSTRUCT* pMouseData = (MSLLHOOKSTRUCT*)lParam;
	/*
	WM_MOUSEWHEEL:鼠标滚轮
	WM_MOUSEMOVE:鼠标移动

	‌WM_LBUTTONDOWN‌：按下鼠标左键（常量值513）‌
	‌WM_LBUTTONUP‌：松开鼠标左键（常量值514）‌
	‌WM_RBUTTONDOWN‌：按下鼠标右键（常量值516）‌
	‌WM_RBUTTONUP‌：松开鼠标右键（常量值517）‌
	‌WM_MBUTTONDOWN‌：按下鼠标中键（常量值519）‌
	‌WM_MBUTTONUP‌：松开鼠标中键（常量值520）‌
	‌WM_XBUTTONDOWN‌：按下XButton1或XButton2（额外侧键，常量值523）‌
	‌WM_XBUTTONUP‌：松开XButton1或XButton2（常量值524）‌
	这些常量属于WM_MOUSEFIRST（鼠标消息起始标识）和WM_MOUSELAST（鼠标消息结束标识）的范围内，
	可通过消息参数进一步判断按键状态（如MK_LBUTTON表示左键按下）‌
	*/
	if (nCode >= 0) {
		if (wParam == WM_MOUSEMOVE) {
			cout << 1 << endl;
			return -1;
		}
	}
	return CallNextHookEx(NULL, nCode, wParam, lParam);
}
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nShowCmd) {
	hhkLowLevelKybd = SetWindowsHookEx(WH_KEYBOARD_LL, KeyboardProc, NULL, 0);
	hHook = SetWindowsHookEx(WH_MOUSE_LL, MouseProc, GetModuleHandle(NULL), 0);
//	while(1);
//	this_thread::sleep_for(chrono::minutes(1));

	GdiplusStartupInput gdiplusStartupInput;
	ULONG_PTR gdiplusToken;
	GdiplusStartup(&gdiplusToken, &gdiplusStartupInput, NULL);
	// 获取屏幕尺寸
	int screenWidth = GetSystemMetrics(SM_CXSCREEN);
	int screenHeight = GetSystemMetrics(SM_CYSCREEN);
	WNDCLASS wc = {};
//	wc.lpfnWndProc = WindowProc;
	wc.hInstance = hInstance;
	wc.lpszClassName = "Safety Game";
	RegisterClass(&wc);

	// 创建全屏置顶窗口
	HWND hwnd = CreateWindowEx(
	            WS_EX_TOPMOST | WS_EX_LAYERED,
	            "SafetyGame",
	            "SafetyGame",
	            WS_POPUP,
	            0, 0,
	            screenWidth, screenHeight,
	            NULL,
	            NULL,
	            hInstance,
	            NULL);

	// 设置透明背景
	SetLayeredWindowAttributes(hwnd, RGB(0, 0, 0), 0, LWA_COLORKEY);
	ShowWindow(hwnd, nShowCmd);
	HWND temp = GetConsoleWindow();
	if (temp) ShowWindow(temp, SW_HIDE);
	UpdateWindow(temp);
	MSG msg = {};
	auto nextFrameTime = chrono::steady_clock::now();
	while (true) {
		while (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE)) {
//			if (msg.message == WM_QUIT) return 0;
			TranslateMessage(&msg);
			DispatchMessage(&msg);
		}
		InvalidateRect(hwnd, nullptr, FALSE);
	}
	GdiplusShutdown(gdiplusToken);
	return 0;
}

