#include <iostream>
#include <chrono>
#include <thread>
#include <windows.h>
using namespace std;


void ClickMouse() {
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
int n;
int main() {
	this_thread::sleep_for(chrono::seconds(3));
	while (1) {
		ClickMouse();
//		this_thread::sleep_for(chrono::milliseconds(100)); // 毫秒数，自己改
	}
}
