#include <algorithm>
#include <windows.h>
#include <gdiplus.h>
#include <iostream>
#include <sstream>
#include <vector>
#include <chrono>
#include <thread>
#include <string>
#include <ctime>
using namespace Gdiplus;
using namespace std;


char* ptr;
HANDLE hMap;
size_t Count;
bool CountUpdate;
bool pointsUpdate;
vector<pair<int, int>> points;
vector<pair<int, int>> templist;
void Draw(HDC hdc) {
	if (pointsUpdate || CountUpdate) {
		RECT rect;
		GetClientRect(WindowFromDC(hdc), &rect);
		FillRect(hdc, &rect, (HBRUSH)GetStockObject(BLACK_BRUSH));
		Graphics graphics(hdc);
		graphics.SetSmoothingMode(SmoothingModeAntiAlias);
		if (pointsUpdate) {
			SolidBrush snakeBrush(Color(0, 0, 0));
			for (auto[x, y] : points) {
				RectF r(
					(REAL)(x),
					(REAL)(y),
					(REAL)1,
					(REAL)1
					);
				graphics.FillRectangle(&snakeBrush, r);
			}
			pointsUpdate = false;
		}
		if (CountUpdate) {
			string text = "Conunt: " + to_string(Count);
			SetTextColor(hdc, RGB(0, 0, 255));
			SetBkMode(hdc, TRANSPARENT);
			TextOut(hdc, 10, 10, text.c_str(), text.length());
			CountUpdate = false;
		}
	}
}

void Update() {
	if (strlen(ptr) > 0) {
		istringstream iss(ptr);
		int x, y;
		while (iss >> x >> y) {
			templist.push_back({x, y});
		}
		if (templist != points) {
			pointsUpdate = true;
			points = templist;
		}
		if (Count != points.size()) {
			CountUpdate = true;
			Count = points.size();
		}
		templist.clear();
		memset(ptr, 0, 1024);
	}
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
	switch (uMsg) {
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

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nShowCmd) {
	// 打开共享内存
	hMap = OpenFileMappingA(FILE_MAP_ALL_ACCESS, FALSE, "ABCD");
	ptr = (char*)MapViewOfFile(hMap, FILE_MAP_ALL_ACCESS, 0, 0, 1024);
	//
	GdiplusStartupInput gdiplusStartupInput;
	ULONG_PTR gdiplusToken;
	GdiplusStartup(&gdiplusToken, &gdiplusStartupInput, NULL);
	// 获取屏幕尺寸
	int screenWidth = GetSystemMetrics(SM_CXSCREEN);
	int screenHeight = GetSystemMetrics(SM_CYSCREEN);
	WNDCLASS wc = {};
	wc.lpfnWndProc = WindowProc;
	wc.hInstance = hInstance;
	wc.lpszClassName = "Draw";
	RegisterClass(&wc);

	// 创建全屏置顶窗口
	HWND hwnd = CreateWindowEx(
	            WS_EX_TOPMOST | WS_EX_LAYERED,
	            "Draw",
	            "Draw",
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
	ShowWindow(GetConsoleWindow(), SW_HIDE);
	UpdateWindow(hwnd);
	MSG msg = {};
	while (true) {
		while (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE)) {
			if (msg.message == WM_QUIT) return 0;
			TranslateMessage(&msg);
			DispatchMessage(&msg);
		}
		Update();
		InvalidateRect(hwnd, nullptr, FALSE);
	}
	GdiplusShutdown(gdiplusToken);
	return 0;
}

