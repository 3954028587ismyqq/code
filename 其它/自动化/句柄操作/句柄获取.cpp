#include <unordered_set>
#include <windows.h>
#include <iostream>
using namespace std;


char title[256];
char className[256];
unordered_set<string> vis;
int main() {
	Sleep(3000);
	HWND hWnd = GetForegroundWindow();
	int ret = GetClassName(hWnd, className, sizeof(className));
	int length = GetWindowTextA(hWnd, title, sizeof(title));
	cout << "句柄: " << hWnd;
	printf("\n类名: %s\n标题: %s\n\n", className, title);
//	while (1) {
//		HWND hWnd = GetForegroundWindow();
//		if (hWnd != NULL) {
//			int ret = GetClassName(hWnd, className, sizeof(className));
//			int length = GetWindowTextA(hWnd, title, sizeof(title));
//			if (ret != 0) {
//				if (!vis.count(string(title))) {
//					cout << "句柄: " << hWnd;
//					printf("\n类名: %s\n标题: %s\n\n", className, title);
//					vis.insert(string(title));
//				}
//			}
//		}
//		Sleep(100);
//	}
	return 0;
}
