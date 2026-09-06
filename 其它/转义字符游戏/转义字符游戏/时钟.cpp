#include <windows.h>
#include <iostream>
#include <chrono>
#include <ctime>
using namespace std;
using namespace chrono;


string last_str, now_str;
int main() {
	system("title 时钟");
	printf("\033[38;2;128;255;15m"); //颜色设置
	printf("\033[?25l"); // 隐藏光标
	time_t now_time;
	time_t last_time = high_resolution_clock::to_time_t(high_resolution_clock::now());
	last_str = ctime(&last_time);
	cout << ctime(&last_time);
	while (1) {
		now_time = high_resolution_clock::to_time_t(high_resolution_clock::now());
		if (now_time != last_time) { //有更新
			now_str = ctime(&now_time);
			for (size_t i = 0; i < last_str.size() - 1; i++) {
				if (last_str[i] != now_str[i]) {
					printf("\033[0;%dH%c", i + 1, now_str[i]); // 设置单个字符
				}
			}
			last_time = now_time;
			last_str = now_str;
		}
	}
}
