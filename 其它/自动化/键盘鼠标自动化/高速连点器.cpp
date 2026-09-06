
#include <windows.h>
#include <vector>
#include <iostream>
#include <thread>
#include <atomic>
#include <chrono>
#include <random>
using namespace std;

atomic<bool> f(false);
vector<thread> ts;
INPUT input[2] = {};
void pool() {
	while (1) {
		while (f.load()) {
			SendInput(2, input, sizeof(INPUT));
			this_thread::sleep_for(chrono::milliseconds(1));
		}
	}
}
LRESULT CALLBACK KeyboardProc(int nCode, WPARAM wParam, LPARAM lParam) {
	if (nCode >= 0) {
		if (wParam == WM_KEYDOWN) {
			KBDLLHOOKSTRUCT* kbdData = reinterpret_cast<KBDLLHOOKSTRUCT*>(lParam);
			int keyCode = kbdData->vkCode;
//			printf("keyCode:%d\n", keyCode);
			if (keyCode == 37 || keyCode == 39) {
				if (keyCode == 37) {
					f.store(true);
				} else if (keyCode == 39) {
					f.store(false);
				}
				// ###################这里注意如果要同时运行多个相同连点器的包return-1注释掉
//				return -1;
			}
		}
	}
	return CallNextHookEx(NULL, nCode, wParam, lParam);
}
int main() {
	input[0].type = INPUT_MOUSE;
	input[0].mi.dwFlags = MOUSEEVENTF_LEFTDOWN;
	input[0].mi.dwExtraInfo = 0;
	input[1].type = INPUT_MOUSE;
	input[1].mi.dwFlags = MOUSEEVENTF_LEFTUP;
	FreeConsole();
	int cnt = 100; // 线程数
	for (int i = 1; i <= cnt; i++) {
		ts.emplace_back(pool);
	}
	// 注册全局键盘钩子
	HHOOK hook = SetWindowsHookEx(WH_KEYBOARD_LL, KeyboardProc, NULL, 0);

	if (hook == NULL) {
		std::cerr << "无法注册键盘钩子" << std::endl;
		return 1;
	}
	// 消息循环
	MSG msg;
	while (GetMessage(&msg, NULL, 0, 0)) {
		TranslateMessage(&msg);
		DispatchMessage(&msg);
	}
	UnhookWindowsHookEx(hook);
	return 0;
}

