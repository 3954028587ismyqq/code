#include <windows.h>
#include <iostream>
#include <vector>
#include <string>

// 用于存储找到的窗口信息
struct WindowInfo {
	HWND hwnd;
	std::string title;
};

std::vector<WindowInfo> taskbarWindows;

// 回调函数：枚举每个顶层窗口时调用
BOOL CALLBACK EnumWindowsProc(HWND hwnd, LPARAM lParam) {
	// 1. 检查窗口是否可见
	if (!IsWindowVisible(hwnd)) {
		return TRUE; // 继续枚举下一个
	}
	
	// 2. 获取窗口扩展样式
	LONG exStyle = GetWindowLong(hwnd, GWL_EXSTYLE);
	
	// 3. 过滤掉工具窗口 (WS_EX_TOOLWINDOW)
	// 工具窗口通常不在任务栏显示按钮
	if (exStyle & WS_EX_TOOLWINDOW) {
		return TRUE;
	}
	
	// 4. 处理拥有者窗口 (Owner Window)
	// 如果一个窗口有拥有者，它通常不显示在任务栏，除非它有 WS_EX_APPWINDOW 样式
	HWND owner = GetWindow(hwnd, GW_OWNER);
	if (owner != NULL) {
		// 如果有拥有者且没有显式声明 APPWINDOW，则跳过
		if (!(exStyle & WS_EX_APPWINDOW)) {
			return TRUE;
		}
	}
	
	// 5. 获取窗口标题（可选，用于验证或展示）
	char* title;
	int len = GetWindowText(hwnd, title, sizeof(title) / sizeof(wchar_t));
	
	// 有些无标题窗口也可能在任务栏，这里我们保留它们，但你可以选择跳过空标题
	// if (len == 0) return TRUE; 
	
	// 将符合条件的窗口加入列表
	WindowInfo info;
	info.hwnd = hwnd;
	info.title = (len > 0) ? std::string(title) : "(无标题)";
	taskbarWindows.push_back(info);
	
	return TRUE; // 继续枚举
}

int main() {
	// 清空之前的结果
	taskbarWindows.clear();
	
	// 开始枚举所有顶层窗口
	EnumWindows(EnumWindowsProc, 0);
	
	std::cout << "找到 " << taskbarWindows.size() << " 个任务栏窗口:" << std::endl;
	std::cout << "----------------------------------------" << std::endl;
	
	// 输出前3个窗口的信息（如果存在）
	int count = 0;
	for (const auto& win : taskbarWindows) {
		std::cout << "句柄: 0x" << std::hex << (ULONG_PTR)win.hwnd 
		<< ", 标题: " << win.title << std::dec << std::endl;
		
	}
	
	if (taskbarWindows.empty()) {
		std::cout << "未找到任何任务栏窗口。" << std::endl;
	}
	
	return 0;
}

