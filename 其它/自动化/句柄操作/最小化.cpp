#include <Windows.h>
#include <iostream>

int main() {
	while (1) {
		getchar();
		Sleep(1000);
		HWND hWnd = GetForegroundWindow();
		if (!ShowWindow(hWnd, SW_MINIMIZE)) {
			std::cout << "常规最小化失败，尝试强制最小化..." << std::endl;
			ShowWindow(hWnd, SW_FORCEMINIMIZE);
		}
		std::cout << "窗口最小化命令已发送。" << std::endl;
	}
	return 0;
}
