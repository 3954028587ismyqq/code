
#include <windows.h>
#include <iostream>

void SetConsoleZoom(int zoomLevel) {
	HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
	if (hOut == INVALID_HANDLE_VALUE) {
		std::cerr << "Failed to get console handle" << std::endl;
		return;
	}
	
	COORD bufferSize = {80, 25}; // 默认缓冲区大小
	SMALL_RECT displayRect = {0, 0, bufferSize.X - 1, bufferSize.Y - 1};
	
	if (!SetConsoleScreenBufferSize(hOut, bufferSize)) {
		std::cerr << "Failed to set buffer size" << std::endl;
		return;
	}
	
	if (!SetConsoleWindowInfo(hOut, TRUE, &displayRect)) {
		std::cerr << "Failed to set window info" << std::endl;
		return;
	}
	
	CONSOLE_FONT_INFOEX cfi;
	cfi.cbSize = sizeof(cfi);
	if (!GetCurrentConsoleFontEx(hOut, FALSE, &cfi)) {
		std::cerr << "Failed to get current font info" << std::endl;
		return;
	}
	
	cfi.dwFontSize.Y = zoomLevel; // 调整字体高度
	if (!SetCurrentConsoleFontEx(hOut, FALSE, &cfi)) {
		std::cerr << "Failed to set font info" << std::endl;
		return;
	}
}

int main() {
	int zoomLevel = 16; // 设置缩放倍率（字体高度）
	SetConsoleZoom(zoomLevel);
	std::cout << "Console zoom set to " << zoomLevel << std::endl;
	return 0;
}
