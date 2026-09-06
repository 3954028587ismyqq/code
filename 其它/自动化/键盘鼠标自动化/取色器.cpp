
#include <Windows.h>
#include <iostream>

int main() {
	while (1) {
		POINT p;
		GetCursorPos(&p);
		// 获取桌面窗口设备上下文
		HDC hdc = GetDC(NULL);
		COLORREF pixel = GetPixel(hdc, p.x, p.y);

		if(pixel != CLR_INVALID) {
			BYTE red = GetRValue(pixel);
			BYTE green = GetGValue(pixel);
			BYTE blue = GetBValue(pixel);

			std::cout << "(" << p.x << ", " << p.y << ")" << std::endl;
			std::cout << "R:" << (int)red
			<< " G:" << (int)green
			<< " B:" << (int)blue;
		} else {
			std::cout << "坐标超出屏幕范围" << std::endl;
		}

		ReleaseDC(NULL, hdc);
//		Sleep(100);
		system("cls");
	}
	return 0;
}

