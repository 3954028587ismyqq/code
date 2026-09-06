#include <algorithm>
#include <windows.h>
#include "type.hpp"
#include <utility>


Color GetRGBValue(int x, int y) {
	// 获取桌面窗口设备上下文
	HDC hdc = GetDC(NULL);
	COLORREF pixel = GetPixel(hdc, x, y);
	ReleaseDC(NULL, hdc);
	
	if(pixel != CLR_INVALID) {
		return pixel;
	} else {
		throw "Beyond the screen range";
	}
}
Color GetPosRBG() {
	POINT p;
	GetCursorPos(&p);
	return GetRGBValue(p.x, p.y);
}


