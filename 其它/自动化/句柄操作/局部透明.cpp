
#include <windows.h>
#include <gdiplus.h>
#pragma comment(lib, "gdiplus.lib")

void SetWindowTransparency(HWND hWnd, int x, int y, int width, int height, BYTE alpha) {
	Gdiplus::GdiplusStartupInput gdiplusStartupInput;
	ULONG_PTR gdiplusToken;
	Gdiplus::GdiplusStartup(&gdiplusToken, &gdiplusStartupInput, NULL);
	
	HDC hdcScreen = GetDC(NULL);
	HDC hdcMem = CreateCompatibleDC(hdcScreen);
	HBITMAP hBmp = CreateCompatibleBitmap(hdcScreen, width, height);
	SelectObject(hdcMem, hBmp);
	
	Gdiplus::Graphics graphics(hdcMem);
	Gdiplus::Color color(alpha, 0, 0, 0);
	Gdiplus::SolidBrush brush(color);
	graphics.FillRectangle(&brush, 0, 0, width, height);
	
	POINT ptDest = { x, y };
	SIZE sizeWnd = { width, height };
	POINT ptSrc = { 0, 0 };
	BLENDFUNCTION blend = { AC_SRC_OVER, 0, alpha, AC_SRC_ALPHA };
	
	UpdateLayeredWindow(hWnd, hdcScreen, &ptDest, &sizeWnd, 
		hdcMem, &ptSrc, 0, &blend, ULW_ALPHA);
	
	DeleteObject(hBmp);
	DeleteDC(hdcMem);
	ReleaseDC(NULL, hdcScreen);
	Gdiplus::GdiplusShutdown(gdiplusToken);
}

