#include <iostream>
#include <windows.h>
using namespace std;


int main() {
	// 获取窗口句柄示例
//	HWND hwnd = FindWindow("MSPaintApp", nullptr);
//	HWND hwnd = FindWindow("GLFW30", nullptr);
	HWND hwnd = (HWND)(UINT_PTR)0x950bf6;
	// 加载本地图标文件
	HICON hIcon = (HICON)LoadImage(
		NULL,
		"D:\\郭嘉祺\\其它\\自动化\\句柄操作\\image\\windows11任务栏48.ico",
		IMAGE_ICON,
		0, 0,
		LR_LOADFROMFILE | LR_DEFAULTSIZE
		);

	if(hIcon) {
		SendMessage(hwnd, WM_SETICON, ICON_BIG, (LPARAM)hIcon);
//		SendMessage(hwnd, WM_SETICON, ICON_SMALL, (LPARAM)hIcon);

		SetWindowPos(hwnd, NULL, 0, 0, 0, 0,
			SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_FRAMECHANGED);

		DestroyIcon(hIcon);
	} else {
		cerr << "图标加载失败" << endl;
		MessageBox(NULL, "图标加载失败", "错误", MB_ICONERROR);
		return 1;
	}
	return 0;
}
