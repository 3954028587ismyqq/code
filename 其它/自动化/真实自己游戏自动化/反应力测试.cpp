#include <windows.h>
#include <vector>
#include <iostream>
#include <thread>
#include <atomic>
#include <chrono>
#include <random>
using namespace std;


POINT p;
HDC hdc = GetDC(NULL);
vector<thread> ts;
void func() {
	while (1) {
		GetCursorPos(&p);
		// 获取桌面窗口设备上下文
		COLORREF pixel = GetPixel(hdc, p.x, p.y);
		if (pixel == RGB(12, 242, 100)) {
			// 模拟鼠标左键按下
			INPUT input = {0};
			input.type = INPUT_MOUSE;
			input.mi.dwFlags = MOUSEEVENTF_LEFTDOWN;
			SendInput(1, &input, sizeof(INPUT));
			// 模拟鼠标左键释放
			ZeroMemory(&input, sizeof(INPUT));
			input.type = INPUT_MOUSE;
			input.mi.dwFlags = MOUSEEVENTF_LEFTUP;
			SendInput(1, &input, sizeof(INPUT));
		}
		Sleep(10);
	}
}
int main() {
	for (int i = 1; i <= 15; i++) {
		ts.emplace_back(func);
		Sleep(1);
	}
	for (thread& it : ts) {
		it.join();
	}
	return 0;
}

