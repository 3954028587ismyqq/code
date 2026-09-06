#include <windows.h>

// 模拟按下并释放一个非字符键 (例如回车)
void SendKeyEnter(HWND hWnd) {
	// VK_RETURN 是回车的虚拟键码
	PostMessage(hWnd, WM_KEYDOWN, VK_RETURN, 0);
	PostMessage(hWnd, WM_KEYUP, VK_RETURN, 0);
}

// 模拟输入一个字符 'A'
void SendCharA(HWND hWnd) {
	// 方法1: 直接发送字符消息 (推荐用于文本输入)
	PostMessage(hWnd, WM_CHAR, 'A', 0);
	
	// 方法2: 模拟完整按键过程 (如果需要触发KeyDown事件监听)
	// PostMessage(hWnd, WM_KEYDOWN, 0x41, 0); // 0x41 is VK_A
	// PostMessage(hWnd, WM_CHAR, 'A', 0);
	// PostMessage(hWnd, WM_KEYUP, 0x41, 0);
}

// 模拟组合键 Ctrl + C
void SendCtrlC(HWND hWnd) {
	PostMessage(hWnd, WM_KEYDOWN, VK_CONTROL, 0);
	PostMessage(hWnd, WM_KEYDOWN, 'C', 0); // 或者 VK_C
	PostMessage(hWnd, WM_CHAR, 3, 0);      // Ctrl+C 的 ASCII 控制码是 3 (ETX)，视应用而定，有时只需发 KeyDown
	PostMessage(hWnd, WM_KEYUP, 'C', 0);
	PostMessage(hWnd, WM_KEYUP, VK_CONTROL, 0);
}
int main() {
	SendCtrlC(GetForegroundWindow());
	return 0;
	
}
