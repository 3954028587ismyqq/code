#include  "ReadScree.hpp"
#include <windows.h>
#include <vector>
#include <iostream>
#include <thread>
#include <atomic>
#include <chrono>
#include <random>
using namespace std;

const int width = 1366;
const int height = 768;


vector<PixelData> screenPixels;
int main() {
	while (1) {
		screenPixels = CaptureScreenPixels();
		for (int i = 0; i < width; i++) {
			for (int j = 0; j < height; j++) {
				auto t = screenPixels[i * height + j];
				// rgb(238, 62, 73)
				if (t.r == 238 && t.g == 62 && t.b == 73) {
					SetCursorPos(i, j);
					INPUT input = {0};
					input.type = INPUT_MOUSE;
					input.mi.dwFlags = MOUSEEVENTF_LEFTDOWN;
					SendInput(1, &input, sizeof(INPUT));
					ZeroMemory(&input, sizeof(INPUT));
					input.type = INPUT_MOUSE;
					input.mi.dwFlags = MOUSEEVENTF_LEFTUP;
					SendInput(1, &input, sizeof(INPUT));
					cout << 1 ;
					break;
				}
			}
		}
		Sleep(10);
	}
	return 0;
}

