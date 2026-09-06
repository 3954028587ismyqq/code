#include <windows.h>
#include <iostream>

// 窗口过程
LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
	switch (uMsg) {
	case WM_DESTROY:
		PostQuitMessage(0);
		return 0;
		
		// 防止被最小化或关闭（可选，增强顽固性）
	case WM_SYSCOMMAND:
		if ((wParam & 0xFFF0) == SC_MINIMIZE || (wParam & 0xFFF0) == SC_CLOSE) {
			return 0; // 忽略最小化和关闭命令
		}
		break;
		
		// 当桌面显示（Win+D）后，系统可能会尝试改变窗口状态
		// 我们可以在这里强制重新置顶
	case WM_ACTIVATE:
	case WM_WINDOWPOSCHANGING:
		// 确保始终保持 TOPMOST
		SetWindowPos(hwnd, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
		break;
	}
	return DefWindowProc(hwnd, uMsg, wParam, lParam);
}

int main() {
	// 1. 注册窗口类
	WNDCLASS wc = {};
	wc.lpfnWndProc = WindowProc;
	wc.hInstance = GetModuleHandle(NULL);
	wc.lpszClassName = "HiddenOverlayClass";
	wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1); // 添加这一行，赋予默认背景色
	
	if (!RegisterClass(&wc)) {
		std::cerr << "窗口类注册失败" << std::endl;
		return 1;
	}
	
	// 2. 创建窗口
	// WS_EX_TOOLWINDOW: 不在任务栏显示，不在 Alt+Tab 显示
	// WS_EX_NOACTIVATE: 点击不会获得焦点，GetForegroundWindow 无法捕获它
	// WS_EX_LAYERED: 支持透明度和鼠标穿透
	// WS_EX_TOPMOST: 初始置顶
	DWORD exStyle = WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_LAYERED | WS_EX_TOPMOST;
	DWORD style = WS_POPUP; // 无边框
	
	HWND hwnd = CreateWindowEx(
		exStyle,
		"HiddenOverlayClass",
		NULL, // 无标题
		style,
		0, 0, 800, 600, // 位置和大小
		NULL, NULL, GetModuleHandle(NULL), NULL
		);
	
	if (!hwnd) {
		std::cerr << "窗口创建失败" << std::endl;
		return 1;
	}
	
	// 3. 设置分层窗口属性
	// LWA_ALPHA: 透明度
	// LWA_COLORKEY: 颜色键（如果需要特定颜色透明）
	// 这里设置为半透明黑色，以便你能看到它存在
	SetLayeredWindowAttributes(hwnd, 0, 100, LWA_ALPHA); // 100/255 透明度
	
	// 4. 如果需要鼠标穿透（即鼠标点击直接作用于它下面的窗口）
	// 取消下面这行的注释即可实现鼠标完全穿透
	// SetWindowLong(hwnd, GWL_EXSTYLE, GetWindowLong(hwnd, GWL_EXSTYLE) | WS_EX_TRANSPARENT);
	
	// 5. 显示窗口
	ShowWindow(hwnd, SW_SHOW);
	
	// 6. 强制置顶循环（对抗 Win+D 等操作的额外保险）
	// 虽然 WM_WINDOWPOSCHANGING 处理了大部分情况，但显式调用更稳妥
	SetWindowPos(hwnd, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
	
	std::cout << "窗口已创建。" << std::endl;
	std::cout << "特征：" << std::endl;
	std::cout << "- 任务栏无图标" << std::endl;
	std::cout << "- 无法通过点击获得焦点 (GetForegroundWindow 无效)" << std::endl;
	std::cout << "- 始终置顶" << std::endl;
	std::cout << "- 按 Ctrl+C 终止程序以关闭窗口" << std::endl;
	
	// 消息循环
	MSG msg;
	while (GetMessage(&msg, NULL, 0, 0)) {
		TranslateMessage(&msg);
		DispatchMessage(&msg);
	}
	
	return 0;
}

