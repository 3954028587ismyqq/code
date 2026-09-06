#include <iostream>
#include <chrono>
#include <vector>
#include <thread>
#include <mutex>
using namespace std;


int n;
mutex mt;
vector<thread> v;
void func(int x) {
	this_thread::sleep_for(chrono::milliseconds(x * 10));
	mt.lock();
	cout << x << " ";
	mt.unlock();
}
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		int x;
		cin >> x;
		v.emplace_back(func, x);
	}
	for (thread& x : v) {
		x.join();
	}
	return 0;
}
