#include <windows.h>
#include <iostream>
#include <vector>
#include <array>


// 屏幕像素结构体
struct PixelData {
	BYTE r;
	BYTE g;
	BYTE b;
};

// 获取屏幕像素数据
std::vector<PixelData> CaptureScreenPixels() {
	std::vector<PixelData> pixels;
	HDC hdcScreen = nullptr;
	HDC hdcMem = nullptr;
	HBITMAP hBitmap = nullptr;
	BITMAPINFO bmi = {0};
	void* pPixels = nullptr;

	do {
		// 1. 获取主屏幕DC
		hdcScreen = GetDC(NULL);
		if (!hdcScreen) break;

		const int width = GetDeviceCaps(hdcScreen, HORZRES);
		const int height = GetDeviceCaps(hdcScreen, VERTRES);

		// 2. 创建兼容DC和位图
		hdcMem = CreateCompatibleDC(hdcScreen);
		if (!hdcMem) break;
		hBitmap = CreateCompatibleBitmap(hdcScreen, width, height);
		if (!hBitmap) break;
		SelectObject(hdcMem, hBitmap);

		// 3. 拷贝屏幕数据到位图
		if (!BitBlt(hdcMem, 0, 0, width, height, hdcScreen, 0, 0, SRCCOPY)) {
			break;
		}

		// 4. 配置BITMAPINFO结构
		bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
		bmi.bmiHeader.biWidth = width;
		bmi.bmiHeader.biHeight = -height; // 负值表示从上到下读取
		bmi.bmiHeader.biPlanes = 1;
		bmi.bmiHeader.biBitCount = 24; // 24位RGB
		bmi.bmiHeader.biCompression = BI_RGB;

		// 5. 获取像素数据
		pixels.resize(width * height);
		if (!GetDIBits(hdcScreen, hBitmap, 0, height, pixels.data(), &bmi, DIB_RGB_COLORS)) {
			break;
		}

		// 清理资源
		DeleteObject(hBitmap);
		DeleteDC(hdcMem);
		ReleaseDC(NULL, hdcScreen);

		return pixels;
	} while (false);

	// 出错时清理资源
	if (hBitmap) DeleteObject(hBitmap);
	if (hdcMem) DeleteDC(hdcMem);
	if (hdcScreen) ReleaseDC(NULL, hdcScreen);

	return {};
}
int screenWidth = GetSystemMetrics(SM_CXSCREEN);
int screenHeight = GetSystemMetrics(SM_CYSCREEN);

