#include <windows.h>
#include <vector>
#include <iostream>
#include <thread>
#include <atomic>
#include <chrono>
#include <random>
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
float n;
int main() {
	while (cin >> n, n) {
		this_thread::sleep_for(chrono::seconds(1));
		ClickMouse();
		this_thread::sleep_for(chrono::microseconds(int(n * 1000100)));
		ClickMouse();
	}
}
