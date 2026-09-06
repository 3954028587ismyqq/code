// 75%,  (554, 454);
#include <queue>
#include <atomic>
#include <iostream>
#include <windows.h>
using namespace std;

INPUT inputs[2];
void ClickMouse(int x, int y) {
	SetCursorPos(x, y);
	SendInput(2, inputs, sizeof(INPUT));
}
int main() {
	inputs[0].type = INPUT_MOUSE;
	inputs[0].mi.dwFlags = MOUSEEVENTF_LEFTDOWN;
	inputs[1].type = INPUT_MOUSE;
	inputs[1].mi.dwFlags = MOUSEEVENTF_LEFTUP;
	Sleep(3000);
	for (int i = 1; i <= 50; i++) {
		for (int y = 0; y <= 4; y++) {
			for (int x = 0; x <= 4; x++) {
				ClickMouse(554 + 60 * x, 454 + 60 * y);
//				Sleep(100);
			}
		}
	}
}
