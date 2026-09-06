// receiver.cpp
#include <windows.h>
#include <iostream>

int main() {
	// 打开共享内存
	HANDLE hMap = OpenFileMappingA(FILE_MAP_ALL_ACCESS, FALSE, "DrawingInstructions");
	char* ptr = (char*)MapViewOfFile(hMap, FILE_MAP_ALL_ACCESS, 0, 0, 1024);
	// 轮询读取
	while (true) {
		if (strlen(ptr) > 0) {
			std::cout << "收到: " << ptr << std::endl;
			memset(ptr, 0, 1024);
		}
		Sleep(10);
	}

	return 0;
}
