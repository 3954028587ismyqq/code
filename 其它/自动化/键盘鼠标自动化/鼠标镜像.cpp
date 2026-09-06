#include <windows.h>
#include <thread>
#include <atomic>
#include <random>
using namespace std;

POINT p;
vector<thread> ts;
HHOOK hHook = NULL;
atomic<bool> f(true);
atomic<bool> flag(false);
int t = GetSystemMetrics(SM_CXSCREEN) >> 1;
void pool() {
	while(f.load()) {
		GetCursorPos(&p);
		if (p.x < t) {
			p.x = t + (t - p.x);
		} else {
			p.x = t - (p.x - t);
		}
		INPUT input = {0};
		input.type = INPUT_MOUSE;
		input.mi.dwFlags = MOUSEEVENTF_MOVE;
		input.mi.dx = max(p.x, (LONG)1000L);
		input.mi.dy = p.y;
		SendInput(1, &input, sizeof(INPUT));
		flag.store(!flag.load());
		this_thread::sleep_for(chrono::milliseconds(10));
	}
}
LRESULT CALLBACK MouseProc(int nCode, WPARAM wParam, LPARAM lParam) {
	if (nCode >= 0) {
		MSLLHOOKSTRUCT* pMouseData = (MSLLHOOKSTRUCT*)lParam;
		if (wParam == WM_MOUSEMOVE) {
			if (flag) {
				return -1;
			}
		}
	}
	return CallNextHookEx(hHook, nCode, wParam, lParam);
}
int main() {
	this_thread::sleep_for(chrono::seconds(3));
	for (int i = 1; i <= 1; i++) {
		ts.emplace_back(pool);
	}
	getchar();
	f.store(false);
	for (thread& it : ts) {
		it.join();
	}
	return 0;
}
