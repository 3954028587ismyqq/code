#include <iostream>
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
	while (1) {
		cin >> n;
		Sleep(3000);
//		system("cls");
		for (int i = 1; i <= n; i++) {
//			cout << i << "\r";
			ClickMouse();
			Sleep(1);
		}
//		system("cls");
	}
}
