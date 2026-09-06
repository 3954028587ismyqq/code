
#include <windows.h>
#include <iostream>
#include <cmath>
#include <chrono>

constexpr int TARGET_X = 633;
constexpr int TARGET_Y = 445;
constexpr double START_ANGLE = 2.18;
constexpr double END_ANGLE = 8.6;
constexpr double ANGLE_STEP = 0.001;

void smoothMove(POINT startPos) {
	double radius = sqrt(pow(TARGET_X - startPos.x, 2) +
		pow(TARGET_Y - startPos.y, 2));

	auto startTime = std::chrono::high_resolution_clock::now();

	for(double angle = START_ANGLE; 1; angle += ANGLE_STEP) {
		int x = TARGET_X + radius * sin(angle);
		int y = TARGET_Y + radius * cos(angle);
		SetCursorPos(x, y);

		// 使用高精度计时器控制帧率
		auto now = std::chrono::high_resolution_clock::now();
		auto elapsed = std::chrono::duration_cast<std::chrono::microseconds>(now - startTime).count();
		int targetDelay = angle * 5; // 动态调整延迟
		if(elapsed < targetDelay) {
			Sleep(1); // 让出CPU时间片
		}
		startTime = now;
		radius += 0.01;
	}
}

int main() {
	POINT currentPos;
	while(true) {
		getchar();
		Sleep(3000);
		GetCursorPos(&currentPos);
		smoothMove(currentPos);
		// 使用WaitForSingleObject替代Sleep减少资源占用
		WaitForSingleObject(GetCurrentThread(), 10);
	}
	return 0;
}

