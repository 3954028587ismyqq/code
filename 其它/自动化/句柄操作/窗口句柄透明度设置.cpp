#include <windows.h>
#include <stdio.h>


int main() {
	Sleep(3000);
	// 获取窗口句柄示例
//	HWND hwnd = FindWindow("MSPaintApp", nullptr);
//	HWND hwnd = FindWindow("GLFW30", nullptr);
//	HWND hwnd = FindWindow("Tauri Window", nullptr);
//	HWND hwnd = FindWindow("Qt5152QWindowIcon", nullptr);
//	HWND hwnd = (HWND)(UINT_PTR)0xb038a;
	HWND hwnd = GetForegroundWindow();

	if(hwnd) {
//		SetWindowTextA(hwnd, "666");
		SetWindowLong(hwnd, GWL_EXSTYLE, GetWindowLong(hwnd, GWL_EXSTYLE) | WS_EX_LAYERED); // 开启透明功能
//		SetWindowPos(hwnd, HWND_NOTOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE); // 置顶
		SetLayeredWindowAttributes(hwnd, RGB(15, 15, 15), 0, LWA_COLORKEY); // 抠色
//		SetLayeredWindowAttributes(hwnd, RGB(0, 0, 0), 10, LWA_ALPHA); // 半透明


	} else {
		printf("no hwnd\n");
	}
	return 0;
}

