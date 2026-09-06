
#include <windows.h>
#include <iostream>
#include <cmath>
#include <chrono>

constexpr int TARGET_X = 676;
constexpr int TARGET_Y = 429;
constexpr double START_ANGLE = 2.18;
constexpr double END_ANGLE = 6.3 + 2.2;

int main() {
	POINT p;
	while(true) {
		getchar();
		Sleep(3000);
		GetCursorPos(&p);
		double radius = sqrt(pow((abs(TARGET_X - p.x)), 2) + pow(abs(TARGET_Y - p.y), 2));

		for(double angle = START_ANGLE; angle <= END_ANGLE; angle += 0.01) {
			int x = TARGET_X + radius * sin(angle);
			int y = TARGET_Y + radius * cos(angle);
			SetCursorPos(x, y);
			Sleep(1);
		}
	}
	return 0;
}

