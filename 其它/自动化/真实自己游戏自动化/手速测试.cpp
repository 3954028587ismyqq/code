#include <windows.h>
#include <vector>
#include <iostream>
#include <thread>
#include <atomic>
#include <chrono>
#include <random>
using namespace std;


atomic<bool> f(true);
vector<thread> ts;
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

//	input.type = INPUT_MOUSE;
//	input.mi.dwFlags = MOUSEEVENTF_RIGHTDOWN;
//	SendInput(1, &input, sizeof(INPUT));
//
//	ZeroMemory(&input, sizeof(INPUT));
//	input.type = INPUT_MOUSE;
//	input.mi.dwFlags = MOUSEEVENTF_RIGHTUP;
//	SendInput(1, &input, sizeof(INPUT));
}
void loop() {
	while (f) {
		ClickMouse();
		Sleep(1);
	}
}
int n;
int main() {
	while (cin >> n, n) {
		this_thread::sleep_for(chrono::seconds(5));
		for (int i = 1; i <= 100; i++) {
			ts.emplace_back(loop);
			Sleep(1);
		}
		this_thread::sleep_for(chrono::seconds(n + 3));
		f.store(false);
		for (thread& it : ts) {
			it.join();
		}
	}
}
