#include <Windows.h>
#include <atomic>
#include <thread>
#include <iostream>
using namespace std;

// 全局状态变量
atomic<bool> g_walkMode(false);          // 移动模式开关 (小碎步/快步)
atomic<bool> g_shootMode(false);         // 射击模式开关 (连点/长按)
atomic<bool> g_programRunning(true);     // 程序运行状态
atomic<bool> g_programPaused(false);     // 程序暂停状态
atomic<bool> g_keyW_Pressed(false);      // 键盘W键状态
atomic<bool> g_mouseLeft_Pressed(false); // 鼠标左键按下状态
atomic<bool> g_ignoreInputEvents(false); // 忽略事件标志 (防止递归)
atomic<bool> g_leftButtonDown(false);    // 鼠标左键状态

// 键盘钩子句柄
HHOOK g_keyboardHook = nullptr;

// 鼠标钩子句柄
HHOOK g_mouseHook = nullptr;

// 模拟按下END键
void SimulateEndKeyDown() {
	INPUT input = {0};
	input.type = INPUT_KEYBOARD;
	input.ki.wVk = VK_END;
	SendInput(1, &input, sizeof(INPUT));
}

// 模拟释放END键
void SimulateEndKeyUp() {
	INPUT input = {0};
	input.type = INPUT_KEYBOARD;
	input.ki.wVk = VK_END;
	input.ki.dwFlags = KEYEVENTF_KEYUP;
	SendInput(1, &input, sizeof(INPUT));
}

// 模拟按下Home键 (原Shift功能)
void SimulateHomeKeyDown() {
	INPUT input = {0};
	input.type = INPUT_KEYBOARD;
	input.ki.wVk = VK_HOME;
	SendInput(1, &input, sizeof(INPUT));
}

// 模拟释放Home键
void SimulateHomeKeyUp() {
	INPUT input = {0};
	input.type = INPUT_KEYBOARD;
	input.ki.wVk = VK_HOME;
	input.ki.dwFlags = KEYEVENTF_KEYUP;
	SendInput(1, &input, sizeof(INPUT));
}

// 模拟按下F9键 (原Page Down功能)
void SimulateF9KeyDown() {
	INPUT input = {0};
	input.type = INPUT_KEYBOARD;
	input.ki.wVk = VK_F9;
	SendInput(1, &input, sizeof(INPUT));
}

// 模拟释放F9键
void SimulateF9KeyUp() {
	INPUT input = {0};
	input.type = INPUT_KEYBOARD;
	input.ki.wVk = VK_F9;
	input.ki.dwFlags = KEYEVENTF_KEYUP;
	SendInput(1, &input, sizeof(INPUT));
}

// 模拟按下鼠标左键
void SimulateMouseLeftDown() {
	INPUT input = {0};
	input.type = INPUT_MOUSE;
	input.mi.dwFlags = MOUSEEVENTF_LEFTDOWN;
	SendInput(1, &input, sizeof(INPUT));
}

// 模拟释放鼠标左键
void SimulateMouseLeftUp() {
	INPUT input = {0};
	input.type = INPUT_MOUSE;
	input.mi.dwFlags = MOUSEEVENTF_LEFTUP;
	SendInput(1, &input, sizeof(INPUT));
}

// 模拟按下并释放INS键
void SimulateInsertKeyPress() {
	INPUT input[2] = {};
	input[0].type = INPUT_MOUSE;
	input[0].mi.dwFlags = MOUSEEVENTF_LEFTDOWN;
	input[0].mi.dwExtraInfo = 7891;
	input[1].type = INPUT_MOUSE;
	input[1].mi.dwFlags = MOUSEEVENTF_LEFTUP;
	input[1].mi.dwExtraInfo = 7891;
	SendInput(2, input, sizeof(INPUT));
}

// 模拟按下并释放END键
void SimulateEndKeyPress() {
	SimulateEndKeyDown();
	SimulateEndKeyUp();
}

// 模拟按下并释放F9键
void SimulateF9KeyPress() {
	SimulateF9KeyDown();
	SimulateF9KeyUp();
}

// 模拟按下向下箭头键
void SimulateDownArrowDown() {
	INPUT input = {0};
	input.type = INPUT_KEYBOARD;
	input.ki.wVk = VK_DOWN;
	SendInput(1, &input, sizeof(INPUT));
	//	cout << "\t按下向下键" << endl;
}

// 模拟释放向下箭头键
void SimulateDownArrowUp() {
	INPUT input = {0};
	input.type = INPUT_KEYBOARD;
	input.ki.wVk = VK_DOWN;
	input.ki.dwFlags = KEYEVENTF_KEYUP;
	SendInput(1, &input, sizeof(INPUT));
	//	cout << "\t释放向下键" << endl;
}

// 模拟按下并释放向下箭头键
void SimulateDownArrowPress() {
	SimulateDownArrowDown();
	this_thread::sleep_for(chrono::milliseconds(10));
	SimulateDownArrowUp();
	this_thread::sleep_for(chrono::milliseconds(10));
}

// 键盘钩子过程
LRESULT CALLBACK KeyboardProc(int nCode, WPARAM wParam, LPARAM lParam) {
	if (nCode >= 0) {
		KBDLLHOOKSTRUCT* pKeyInfo = (KBDLLHOOKSTRUCT*)lParam;

		if (wParam == WM_KEYDOWN) {
			// 检测大键盘0按下 - 切换射击模式
			if (pKeyInfo->vkCode == 0x30) {
				g_shootMode = !g_shootMode;
				system("cls");
				cout << "程序已启动。按大键盘0切换射击模式，按住鼠标左键触发连续点击" << endl;
				cout << "当前射击模式: " << (g_shootMode ? "连点" : "长按") << endl;
				cout << "当前移动模式: " << (g_walkMode ? "小碎步" : "快步") << endl;
				cout << "按F12键退出程序" << endl;
			}
			// 检测Delete键按下 - 切换移动模式
			else if (pKeyInfo->vkCode == VK_DELETE) {
				g_walkMode = !g_walkMode;
				system("cls");
				cout << "程序已启动。按大键盘0切换射击模式，按住鼠标左键触发连续点击" << endl;
				cout << "当前射击模式: " << (g_shootMode ? "连点" : "长按") << endl;
				cout << "当前移动模式: " << (g_walkMode ? "小碎步" : "快步") << endl;
				cout << "按F12键退出程序" << endl;
			}
			// 检测F12键按下 - 退出程序
			else if (pKeyInfo->vkCode == VK_F12) {
				PostQuitMessage(0);
				exit(0);
			}
			// 检测F11键按下 - 暂停/恢复程序
			else if (pKeyInfo->vkCode == VK_F11) {
				g_programPaused = !g_programPaused;
			}
		}

		// 处理W键按下/释放事件
		if (pKeyInfo->vkCode == 0x57) { // W键
			if (!g_walkMode) {
				if (wParam == WM_KEYDOWN && !g_keyW_Pressed) {
					SimulateDownArrowDown();
				} else if (wParam == WM_KEYUP) {
					SimulateDownArrowUp();
				}
			}
			g_keyW_Pressed = (wParam == WM_KEYDOWN);
		}
		//		// 处理非连点模式下的INS键事件
		//		else if (!g_shootMode && !g_ignoreInputEvents && pKeyInfo->vkCode == VK_INSERT) {
		//			if (wParam == WM_KEYDOWN) {
		//				g_ignoreInputEvents = true;
		//				SimulateMouseLeftDown();
		//				g_leftButtonDown = true;
		//				g_ignoreInputEvents = false;
		//			} else if (wParam == WM_KEYUP) {
		//				g_ignoreInputEvents = true;
		//				SimulateMouseLeftUp();
		//				g_leftButtonDown = false;
		//				g_ignoreInputEvents = false;
		//			}
		//		}
	}
	return CallNextHookEx(g_keyboardHook, nCode, wParam, lParam);
}

// 鼠标钩子过程
LRESULT CALLBACK MouseProc(int nCode, WPARAM wParam, LPARAM lParam) {
	if (nCode >= 0 && !g_ignoreInputEvents) {
		//		MOUSEHOOKSTRUCT* pMouseHook = (MOUSEHOOKSTRUCT*)lParam;
		MSLLHOOKSTRUCT* pMouseHook = (MSLLHOOKSTRUCT*)lParam;
		ULONG_PTR customInfo = pMouseHook->dwExtraInfo;
		if (customInfo == 7891) {
			return CallNextHookEx(g_mouseHook, nCode, wParam, lParam);
		}
		// 检测鼠标左键按下
		if (wParam == WM_LBUTTONDOWN) {
			g_mouseLeft_Pressed = true;
			g_leftButtonDown = true;
			if (!g_shootMode) {
				g_ignoreInputEvents = true;
				//				SimulateInsertKeyDown();
				g_ignoreInputEvents = false;
			}
		}
		// 检测鼠标左键释放
		else if (wParam == WM_LBUTTONUP) {
			g_mouseLeft_Pressed = false;
			g_leftButtonDown = false;
			if (!g_shootMode) {
				g_ignoreInputEvents = true;
				//				SimulateInsertKeyUp();
				g_ignoreInputEvents = false;
			}
		}
	}
	return CallNextHookEx(g_mouseHook, nCode, wParam, lParam);
}

// 自动操作线程函数
void AutoActionThread() {
	while (true) {
		// 处理程序暂停状态
		if (g_programPaused) {
			SimulateHomeKeyUp();
			while (g_programPaused) {
				this_thread::sleep_for(chrono::milliseconds(10));
			}
			SimulateHomeKeyDown();
		}

		// 自动测距功能
		SimulateF9KeyPress();

		// 小碎步功能
		if (g_keyW_Pressed && g_walkMode) {
			//			cout << "触发小碎步" << endl;
			SimulateDownArrowPress();
		}

		// 射击功能
		if (g_leftButtonDown) {
			if (g_shootMode) {
				SimulateInsertKeyPress(); // 连点模式
			}
			//			if (g_mouseLeft_Pressed || g_shootMode) {
			//				SimulateEndKeyPress(); // 辅助功能
			//			}
		}

		// 降低CPU占用
		this_thread::sleep_for(chrono::milliseconds(1));
	}
}

int main() {
	// 设置控制台标题
	SetConsoleTitle("辅助器(瓜起牌)");

	// 显示程序信息和操作说明
	cout << "程序已启动。按大键盘0切换射击模式，按住鼠标左键触发连续点击" << endl;
	cout << "当前射击模式: " << (g_shootMode ? "连点" : "长按") << endl;
	cout << "当前移动模式: " << (g_walkMode ? "小碎步" : "快步") << endl;
	cout << "按F12键退出程序" << endl;

	// 设置键盘钩子
	g_keyboardHook = SetWindowsHookEx(WH_KEYBOARD_LL, KeyboardProc, NULL, 0);
	if (!g_keyboardHook) {
		cerr << "无法安装键盘钩子!" << endl;
		return 1;
	}

	// 设置鼠标钩子
	g_mouseHook = SetWindowsHookEx(WH_MOUSE_LL, MouseProc, NULL, 0);
	if (!g_mouseHook) {
		cerr << "无法安装鼠标钩子!" << endl;
		UnhookWindowsHookEx(g_keyboardHook);
		return 1;
	}

	// 初始化按下Home键
	SimulateHomeKeyDown();

	// 启动自动操作线程
	thread actionThread(AutoActionThread);

	// 消息循环 (保持钩子工作)
	MSG msg;
	while (g_programRunning && GetMessage(&msg, NULL, 0, 0)) {
		TranslateMessage(&msg);
		DispatchMessage(&msg);
	}

	// 清理资源
	UnhookWindowsHookEx(g_keyboardHook);
	UnhookWindowsHookEx(g_mouseHook);

	// 等待操作线程结束
	if (actionThread.joinable()) {
		actionThread.join();
	}

	cout << "程序已退出" << endl;
	return 0;
}
