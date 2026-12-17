#include <iostream>
using namespace std;


long long cnt = 0;
int n, t, l, r, st;
int a[1000005];
int main() {
	cin >> n >> t;
	for (int i = 1; i <= n; i++) {
		cin >> l >> r;
		a[l] = max(a[l], r);
	}
	for (int i = 1;i <= t; i++) {
		a[i] = max(a[i - 1], a[i]);
	}
	st = 1;
	while (st <= t) {
		if (a[st] >= st) {
			st = a[st] + 1;
		} else {
			cout << -1 << endl;
			return 0;
		}
		cnt++;
	}
	cout << cnt << endl;
	return 0;
}
