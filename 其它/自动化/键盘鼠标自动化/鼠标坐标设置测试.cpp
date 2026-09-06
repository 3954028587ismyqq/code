#include <windows.h>
#include <vector>
#include <iostream>
#include <thread>
#include <atomic>
#include <chrono>
#include <random>
using namespace std;

atomic<bool> f(true);
vector<thread> ts;
void set(int x = -1, int y = -1) {
	POINT p;
	GetCursorPos(&p);
	thread_local static mt19937 gen(random_device{}());
	int sx, ex, sy, ey;
	int t = 1; // 偏移量
//	sx = 0, ex = 1919, sy = 0, ey = 1079;						//纯随机
	sx = p.x - t, ex = p.x + t, sy = p.y - t, ey = p.y + t;		//鼠标小抖
	uniform_int_distribution<int> x_dist(sx, ex);
	uniform_int_distribution<int> y_dist(sy, ey);

	if (x == -1) {
		x = x_dist(gen);
//      x = p.x;
	}
	if (y == -1) {
		y = y_dist(gen);
//      y = p.y;
	}
	SetCursorPos(x, y);
}

void pool() {
//	while (1) {
	while(f.load()) {
		POINT p;
		GetCursorPos(&p);
//		SetCursorPos(p.x + 500, p.y);
		this_thread::sleep_for(chrono::milliseconds(1));
		set();
//		SetCursorPos(p.x, p.y);
//		this_thread::sleep_for(chrono::milliseconds(1));
	}
//	}
}

int main() {
//	return 0;
	this_thread::sleep_for(chrono::seconds(3));
//	thread t1(pool), t2(pool), t3(pool), t4(pool), t5(pool);
	for (int i = 1; i <= 1; i++) {
		ts.emplace_back(pool);
	}
//	while(1) {
//		getchar();
//		f.store(false);
//		getchar();
//		f.store(true);
//	}
	getchar();
	f.store(false);
	for (thread& it : ts) {
		it.join();
	}
	return 0;
}
