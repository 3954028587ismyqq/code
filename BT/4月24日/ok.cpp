#include <Windows.h>
#include <iostream>
#include <chrono>
#include <thread>
using namespace std;


MSG msg;
HHOOK g_mouseHook;
HHOOK g_keyboardHook;
LRESULT CALLBACK KeyboardProc(int nCode, WPARAM wParam, LPARAM lParam) {
	if (nCode < 0) {
		return CallNextHookEx(g_keyboardHook, nCode, wParam, lParam);
	}
	this_thread::sleep_for(chrono::milliseconds(50));
	cout << 1;
	return CallNextHookEx(g_keyboardHook, nCode, wParam, lParam);
}

LRESULT CALLBACK MouseProc(int nCode, WPARAM wParam, LPARAM lParam) {
	if (nCode < 0) {
		return CallNextHookEx(g_mouseHook, nCode, wParam, lParam);
	}
	return CallNextHookEx(g_mouseHook, nCode, wParam, lParam);
}
int main() {
	g_keyboardHook = SetWindowsHookEx(WH_KEYBOARD_LL, KeyboardProc, NULL, 0);
	g_mouseHook = SetWindowsHookEx(WH_MOUSE_LL, MouseProc, NULL, 0);
	while (GetMessage(&msg, NULL, 0, 0)) {
		TranslateMessage(&msg);
		DispatchMessage(&msg);
	}
	UnhookWindowsHookEx(g_keyboardHook);
	UnhookWindowsHookEx(g_mouseHook);
	return 0;
}
