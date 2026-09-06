#include <windows.h>
using namespace std;


int main() {
	Sleep(5000);
	while (1) {
//		INPUT input = {0};
//		input.type = INPUT_MOUSE;
//		input.mi.dwFlags = MOUSEEVENTF_LEFTDOWN;
//		SendInput(1, &input, sizeof(INPUT));
//		ZeroMemory(&input, sizeof(INPUT));
//		input.type = INPUT_MOUSE;
//		input.mi.dwFlags = MOUSEEVENTF_LEFTUP;
//		SendInput(1, &input, sizeof(INPUT));
//		Sleep(100);
		keybd_event(VK_SPACE, 0, 0, 0);
		keybd_event(VK_SPACE, 0, KEYEVENTF_KEYUP, 0);
		Sleep(20);
		keybd_event(VK_SPACE, 0, 0, 0);
		keybd_event(VK_SPACE, 0, KEYEVENTF_KEYUP, 0);
//		keybd_event(VK_RETURN, 0, 0, 0);
//		keybd_event(VK_RETURN, 0, KEYEVENTF_KEYUP, 0);
//		Sleep(100);
	}
	return 0;
}
