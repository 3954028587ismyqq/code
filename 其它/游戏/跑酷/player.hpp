#include <windows.h>
#include "prop.hpp"


class player {
public:
	int w, h;
	double x, y;
	double dx, dy;
	double speed, movement;
	double lux, luy, rdx, rdy;
	void Draw(HDC hdc) {
		RECT r{lux, luy, rdx, rdy};
		// 创建RGB彩色画笔（例如红色：RGB(255,0,0)）
		HBRUSH hBrush = CreateSolidBrush(RGB(20, 255, 255));
		FillRect(hdc, &r, hBrush);
		DeleteObject(hBrush); // 记得释放画笔资源
	}
};

