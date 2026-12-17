#include <iostream>
using namespace std;


int n, m, ans;
int l, r, mid;
int a[200010];
bool check(int x) {
	int s = 0, p = m - 1;
	for (int i = 1; i <= n; i++) {
		if (s + a[i] > x) {
			if (!p) return false;
			s = 0;
			p--;
		}
		s += a[i];
	}
	return true;
}
int main() {
	cin >> n >> m;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
		r += a[i];
		l = max(l, a[i]);
	}
	while (l <= r) {
		mid = (l + r) >> 1;
		if (check(mid)) {
			ans = mid;
			r = mid - 1;
		} else {
			l = mid + 1;
		}
	}
	cout << ans << endl;
	return 0;
}
