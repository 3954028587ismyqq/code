#include <windows.h>
#include <iostream>
#include <string>

// 定义要发送的目标窗口标题（例如：无标题 - 记事本）
// 注意：如果窗口标题变化，需要修改此处或使用类名 "Notepad"
const std::string TARGET_WINDOW_TITLE = "无标题 - Notepad"; 
// 如果找不到窗口，可以尝试使用类名：
// const char* TARGET_CLASS_NAME = "Notepad"; 

int main() {
	// 1. 获取目标窗口句柄
	// FindWindow(类名, 窗口标题)。如果类名未知可传 NULL，反之亦然。
	HWND hWnd = FindWindowA(NULL, TARGET_WINDOW_TITLE.c_str());
	
	if (hWnd == NULL) {
		std::cerr << "错误：未找到标题为 \"" << TARGET_WINDOW_TITLE << "\" 的窗口。" << std::endl;
		std::cerr << "请确保目标程序已运行，且标题匹配。" << std::endl;
		return 1;
	}
	
	std::cout << "找到窗口句柄: " << hWnd << std::endl;
	std::cout << "正在发送字符 'A' ..." << std::endl;
	Sleep(3000);
	
	// 2. 使用 PostMessage 发送消息
	// WM_CHAR: 表示字符消息
	// 'A':    wParam，要发送的字符 ASCII 码
	// 0:      lParam，附加信息，对于 WM_CHAR 通常不需要复杂构造，设为 0 即可被大多数标准控件接收
	
	BOOL result = PostMessageA(hWnd, WM_CHAR, 'A', 0);
	
	if (result) {
		std::cout << "消息已成功放入队列。" << std::endl;
	} else {
		std::cerr << "发送失败。错误代码: " << GetLastError() << std::endl;
		
		// 常见错误 5 (Access Denied) 通常是因为 UIPI (用户界面特权隔离)
		// 即：当前程序权限低于目标程序（例如：普通权限程序向管理员权限程序发消息）
		if (GetLastError() == 5) {
			std::cerr << "提示：尝试以管理员身份运行此程序。" << std::endl;
		}
	}
	
	return 0;
}

