#include <windows.h>
#include <iostream>
#include <string>
#include <vector>

// 定义一个结构体来存储找到的窗口信息
struct WindowInfo {
	HWND hwnd;
	std::string title;
	std::string className;
	DWORD processId;
};

std::vector<WindowInfo> foundWindows;

// 回调函数：EnumWindows 会对每个顶层窗口调用此函数
BOOL CALLBACK EnumWindowsProc(HWND hwnd, LPARAM lParam) {
	// 1. 可选过滤：只处理可见窗口
	// 如果目标是查找那些“隐形”但存在的窗口，可以注释掉下面这行
	if (!IsWindowVisible(hwnd)) {
		return TRUE; 
	}
	
	// 2. 获取扩展窗口样式 (Extended Window Style)
	LONG_PTR exStyle = GetWindowLongPtr(hwnd, GWL_EXSTYLE);
	
	// 3. 检查是否同时具备 WS_EX_TOOLWINDOW 和 WS_EX_TOPMOST
	// WS_EX_TOOLWINDOW: 0x00000080
	// WS_EX_TOPMOST:    0x00000008
	if ((exStyle & WS_EX_TOOLWINDOW) && (exStyle & WS_EX_TOPMOST)) {
		
		// 4. 获取窗口标题和类名
		char title[256] = {0};
		char className[256] = {0};
		GetWindowTextA(hwnd, title, sizeof(title));
		GetClassNameA(hwnd, className, sizeof(className));
		
		// 5. 获取所属进程 ID
		DWORD processId = 0;
		GetWindowThreadProcessId(hwnd, &processId);
		
		// 6. 保存结果
		WindowInfo info;
		info.hwnd = hwnd;
		info.title = std::string(title);
		info.className = std::string(className);
		info.processId = processId;
		foundWindows.push_back(info);
	}
	
	// 返回 TRUE 继续枚举下一个窗口
	return TRUE;
}

int main() {
	std::cout << "正在扫描具有 [WS_EX_TOOLWINDOW] 和 [WS_EX_TOPMOST] 特征的窗口..." << std::endl;
	std::cout << "--------------------------------------------------------" << std::endl;
	
	// 开始枚举所有顶层窗口
	EnumWindows(EnumWindowsProc, 0);
	
	if (foundWindows.empty()) {
		std::cout << "未找到符合条件的窗口。" << std::endl;
	} else {
		for (const auto& win : foundWindows) {
			std::cout << "句柄 (HWND):   0x" << std::hex << (uintptr_t)win.hwnd << std::dec << std::endl;
			std::cout << "标题:          " << (win.title.empty() ? "[无标题]" : win.title) << std::endl;
			std::cout << "类名:          " << win.className << std::endl;
			std::cout << "进程 ID (PID): " << win.processId << std::endl;
			std::cout << "--------------------------------------------------------" << std::endl;
		}
	}
	
	return 0;
}

