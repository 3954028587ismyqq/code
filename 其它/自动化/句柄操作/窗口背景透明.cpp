#include <fstream>
#include <sstream>
#include <iostream>
#include <windows.h>


LRESULT CALLBACK WindowProc(HWND, UINT, WPARAM, LPARAM);
void ApplyTransparency(HWND hwnd);

void HideWindow() {
	HWND hwnd = GetConsoleWindow();
	if(hwnd) ShowWindow(hwnd, SW_HIDE);
}
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE, LPSTR, int nCmdShow) {
	const char CLASS_NAME[] = "TransparentWindowClass";

	WNDCLASS wc = {};
	wc.lpfnWndProc = WindowProc;
	wc.hInstance = hInstance;
	wc.lpszClassName = CLASS_NAME;
	RegisterClass(&wc);

	// 获取屏幕尺寸
	int screenWidth = GetSystemMetrics(SM_CXSCREEN);
	int screenHeight = GetSystemMetrics(SM_CYSCREEN);

	// 创建窗口时使用全屏尺寸和置顶样式
	HWND hwnd = CreateWindowEx(
		WS_EX_TOPMOST,  // 置顶样式
		CLASS_NAME,
		"透明背景+不透明矩形",
		WS_POPUP,       // 无边框窗口样式
		0, 0,           // 位置
		screenWidth, screenHeight, // 全屏尺寸
		NULL,
		NULL,
		hInstance,
		NULL
	);
//	HideWindow();
	ApplyTransparency(hwnd);
	ShowWindow(hwnd, SW_SHOW);

	MSG msg;
	while (GetMessage(&msg, NULL, 0, 0)) {
		TranslateMessage(&msg);
		DispatchMessage(&msg);
	}
	return 0;
}

void ApplyTransparency(HWND hwnd) {
	SetWindowLong(hwnd, GWL_EXSTYLE,
		GetWindowLong(hwnd, GWL_EXSTYLE) | WS_EX_LAYERED);
	SetLayeredWindowAttributes(hwnd, RGB(0,0,0), 0, LWA_COLORKEY);
}


LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
	switch (uMsg) {
		case WM_PAINT: {
			PAINTSTRUCT ps;
			HDC hdc = BeginPaint(hwnd, &ps);
			
			RECT clientRect;
			GetClientRect(hwnd, &clientRect);
			HBRUSH bgBrush = CreateSolidBrush(RGB(0,0,0));
			FillRect(hdc, &clientRect, bgBrush);
			DeleteObject(bgBrush);
			
			
			// 使用NULL_BRUSH避免填充
			HBRUSH hNullBrush = (HBRUSH)GetStockObject(NULL_BRUSH);
			HPEN rectPen = CreatePen(PS_SOLID, 2, RGB(0, 255, 0));
			
			HGDIOBJ oldBrush = SelectObject(hdc, hNullBrush);
			HGDIOBJ oldPen = SelectObject(hdc, rectPen);
			
			std::ifstream file("1.txt");
			std::string line;
			if (file.is_open()) {
				printf("open file ok!\n");
				int sx, sy, ex, ey;
				while (file >> sx >> sy >> ex >> ey) {
					printf("%d %d %d %d\n", sx, sy, ex, ey);
					Rectangle(hdc, sx, sy, ex, ey);
				}
			} else {
				printf("open file not!\n");
			}
			SelectObject( hdc, oldBrush);
			SelectObject(hdc, oldPen);
			DeleteObject(rectPen);
			
			EndPaint(hwnd, &ps);
			ApplyTransparency(hwnd);
			return 0;
		}
		case WM_DESTROY: {
			PostQuitMessage(0);
			return 0;
		}
		default:
			return DefWindowProc(hwnd, uMsg, wParam, lParam);
	}
}

