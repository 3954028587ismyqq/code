#define UNICODE
#define _UNICODE
#include <ctime>
#include <vector>
#include <chrono>
#include <thread>
#include <string>
#include <fstream>
#include <iostream>
#include <algorithm>
#include <windows.h>
#include <gdiplus.h>
using namespace Gdiplus;
using namespace std;


std::chrono::milliseconds GetFrameDuration();

std::chrono::milliseconds GetFrameDuration() {
	return std::chrono::milliseconds(50);
}

void Draw(HDC hdc) {
	RECT clientRect;
	GetClientRect(WindowFromDC(hdc), &clientRect);
	FillRect(hdc, &clientRect, (HBRUSH)GetStockObject(BLACK_BRUSH)); // 黑填充背景?:ml-citation{ref="1,2" data="citationList"}

	Graphics graphics(hdc);
	graphics.SetSmoothingMode(SmoothingModeAntiAlias);

	// 红边框设置
	Pen redPen(Color(255, 0, 0), 2); // 2像素宽红边框?:ml-citation{ref="4" data="citationList"}

	fstream file("rect.rt");
	int x, y, i, j;
	while (file >> x >> y >> i >> j) {
		Rect rect(
			(REAL)min(x, i),  // 左上角X（取较小值）
			(REAL)min(y, j),  // 左上角Y（取较小值）
			(REAL)abs(i - x), // 宽度（绝对值保证正值）
			(REAL)abs(j - y)  // 高度（绝对值保证正值）
		);
		graphics.DrawRectangle(&redPen, rect); // 绘制红边框?:ml-citation{ref="3,4" data="citationList"}
	}
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
	switch (uMsg) {
	case WM_KEYDOWN:
		switch (wParam) {
		}
		break;
		case WM_PAINT: {
			PAINTSTRUCT ps;
			HDC hdc = BeginPaint(hwnd, &ps);
			Draw(hdc);
			EndPaint(hwnd, &ps);
			break;
		}
	case WM_DESTROY:
		PostQuitMessage(0);
		return 0;
	}
	return DefWindowProc(hwnd, uMsg, wParam, lParam);
}

void HideWindow() {
	HWND hwnd = GetConsoleWindow();
	if (hwnd) ShowWindow(hwnd, SW_HIDE);
}
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nShowCmd) {
	GdiplusStartupInput gdiplusStartupInput;
	ULONG_PTR gdiplusToken;
	GdiplusStartup(&gdiplusToken, &gdiplusStartupInput, NULL);

	srand(time(nullptr));

	// 获取屏幕尺寸
	int screenWidth = GetSystemMetrics(SM_CXSCREEN);
	int screenHeight = GetSystemMetrics(SM_CYSCREEN);
	WNDCLASS wc = {};
	wc.lpfnWndProc = WindowProc;
	wc.hInstance = hInstance;
	wc.lpszClassName = L"SnakeGame";
	RegisterClass(&wc);

	// 创建全屏置顶窗口
	HWND hwnd = CreateWindowEx(
		WS_EX_TOPMOST | WS_EX_LAYERED,
		L"SnakeGame",
		L"SnakeGame",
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
	HideWindow();
	UpdateWindow(hwnd);

	MSG msg = {};
	auto nextFrameTime = std::chrono::steady_clock::now();
	while (true) {
		while (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE)) {
			if (msg.message == WM_QUIT) return 0;
			TranslateMessage(&msg);
			DispatchMessage(&msg);
		}

		InvalidateRect(hwnd, nullptr, FALSE);

		nextFrameTime += GetFrameDuration();
		std::this_thread::sleep_until(nextFrameTime);
	}
	GdiplusShutdown(gdiplusToken);
	return 0;
}
