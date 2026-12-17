#include <iostream>
#include <queue>
using namespace std;


long long n, t;
long long a[20010];
long long l, r, mid, ans;
//priority_queue<long long, vector<long long>, greater<long long>> test;
bool cheak(long long k) {
	priority_queue<long long, vector<long long>, greater<long long>> task;
	long long end_time = 0;
	while (k--) {
		task.push(0);
	}
	for (long long i = 1; i <= n; i++) {
		long long x = task.top();
		if (x + a[i] > t) return false;
		task.pop();
		task.push(x + a[i]);
//		end_time = x + a[i];
//		while (task.size()) {
//			test.push(task.top());
//			cout << task.top() << " ";
//			task.pop();
//		} 
//		swap(test, task);
//		cout << endl;
	}
//	while(task.size()) task.pop();
//	printf("\033[32m%d\n", end_time);
	return true;
}
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) cin >> a[i];
	cin >> t;
	l = 1, r = n;
	ans = 0x3fffffff;
//	cout << l << " ~ " << r << endl;
//	while (l <= r) {
//		mid = (l + r) >> 1;
////		printf("\033[38;2;255;255;0m%d", mid);
//		if (cheak(mid)) {
////			printf("\033[32mYes\n");
//			ans = min(ans, mid);
//			r = mid - 1;
//		} else {
////			printf("\033[31mNo\n");
//			l = mid + 1;
//		}
////		cout << "\033[0m" << l << " ~ " << r << endl;
//	}
//	printf("\033[0m");
	for (int i = 1; i <= n; i++) {
		if (cheak(i)) {
			cout << i << endl;
			return 0;
		}
	}
	cout << "不可能做到" << endl;
	return 0;
}
