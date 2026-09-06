#include <windows.h>
#include <iostream>
#include <fstream>
#include <vector>
#include <thread>


int top = 0, top2 = 0;
std::string esc{"EXITEXIT"};
std::string key{"GUOJIAQIGUOJIAQI"};
void appendToFile(const std::string& filename, const std::string& content) {
	std::ofstream file(filename, std::ios::app);
	if (file.is_open()) {
		file << content;
		file.close();
	}
}
void deleteLastLines(const std::string& filename, int numLines) {
	std::ifstream inFile(filename);
	if (!inFile.is_open()) return;
	std::vector<std::string> lines;
	std::string line;
	while (std::getline(inFile, line)) {
		lines.push_back(line);
	}
	inFile.close();
	if (numLines >= lines.size()) {
		std::ofstream outFile(filename, std::ios::out | std::ios::trunc);
		outFile.close();
	} else {
		std::ofstream outFile(filename, std::ios::out | std::ios::trunc);
		for (size_t i = 0; i < lines.size() - numLines; ++i) {
			outFile << lines[i] << '\n';
		}
		outFile.close();
	}
}
LRESULT CALLBACK KeyboardProc(int nCode, WPARAM wParam, LPARAM lParam) {
	KBDLLHOOKSTRUCT* pKeyInfo = (KBDLLHOOKSTRUCT*)lParam;
	if (nCode >= 0) {
		PKBDLLHOOKSTRUCT p = (PKBDLLHOOKSTRUCT)lParam;
		if (wParam == WM_KEYDOWN) {
			char ch = (char)MapVirtualKey(p->vkCode, MAPVK_VK_TO_CHAR);
			if (key[top] == ch) {
				top++;
				if (top == key.size()) {
					std::ifstream inFile("C:\\Windows\\System32\\drivers\\etc\\hosts");
					if (inFile.is_open()) {
						std::vector<std::string> lines;
						std::string line;
						while (std::getline(inFile, line)) {
							lines.push_back(line);
						}
						inFile.close();
						if (lines[lines.size() - 1] == "127.0.0.1 www.bilibili.com") {
							deleteLastLines("C:\\Windows\\System32\\drivers\\etc\\hosts", 2);
						} else {
							appendToFile("C:\\Windows\\System32\\drivers\\etc\\hosts", "127.0.0.1 www.douyin.com\n127.0.0.1 www.bilibili.com\n");
						}
//						system("start cmd");
					} else {
						std::cout << 1;
					}
					top = 0;
				}
			} else {
				top = 0;
			}
			if (esc[top2] == ch) {
				top2++;
				if (top2 == esc.size()) {
					exit(0);
				}
			} else {
				top2 = 0;
			}
		}
	}
	return CallNextHookEx(NULL, nCode, wParam, lParam);
}

int main() {
	HHOOK hhkLowLevelKybd = SetWindowsHookEx(WH_KEYBOARD_LL, KeyboardProc, NULL, 0);
	MSG msg;
	while (GetMessage(&msg, NULL, 0, 0)) {
		TranslateMessage(&msg);
		DispatchMessage(&msg);
	}
	UnhookWindowsHookEx(hhkLowLevelKybd);
	return 0;
}
/*
C:\Windows\System32\drivers\etc
*/
