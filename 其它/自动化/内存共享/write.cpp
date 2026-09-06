#include <windows.h>
#include <iostream>
#include <string>
#include <cstring>
using namespace std;


const char* SHM_NAME = "ABCD";
const DWORD BUF_SIZE = 1024;
int main() {
	HANDLE hMapFile = CreateFileMapping(
		INVALID_HANDLE_VALUE,
		NULL,
		PAGE_READWRITE,
		0,
		BUF_SIZE,
		SHM_NAME
	);
	LPCTSTR pBuf = (LPTSTR)MapViewOfFile(
		hMapFile,
		FILE_MAP_ALL_ACCESS,
		0,
		0,
		BUF_SIZE
	);
	while (true) {
		string msg;
		cout << "发送:";
		cin >> msg;
//		if (pBuf > 0) {
//			cout << "目标程序尚未输入上一指令，请稍后重试" << endl;
//		} else {
			size_t len = msg.length();
			len = min(len, (size_t)BUF_SIZE - 1);
			memcpy((void*)pBuf, msg.c_str(), len);
			((char*)pBuf)[len] = '\0';
//		}
	}
	UnmapViewOfFile(pBuf);
	CloseHandle(hMapFile);
	return 0;
}

