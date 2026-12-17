#include <iostream>
#include <vector>
using namespace std;


int n, m, ans;
int a[500010];
int b[500010];
int c[500010];
void update(int i, int val) {
	while (i <= n) {
		c[i] = max(c[i], val);
		i += i & -i;
	}
}
int query(int i) {
	int res = 0;
	while (i > 0) {
		res = max(res, c[i]);
		i -= i & -i;
	}
	return res;
}
void f() {
	for (int i = 1; i <= n; i++) {
		c[i] = 0;
		b[i] = a[i];
	}
	sort(b + 1, b + n + 1);
	m = unique(b + 1, b + n + 1) - b - 1;
	for (int x : a) {
		int rank = lower_bound(b + 1, b + n + 1, x) - a;
		int idx = m - rank + 1;
		int dp = query(idx) + 1;
		ans += dp - 1;
		update(idx, dp);
	}
}
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
	}
	f();
	for (int i = 1; i + i <= n; i++) {
		a[i] = -a[i];
		swap(a[i], a[n - i + 1]);
		a[i] = -a[i];
	}
	f();
	cout << ans / 2 << endl;
	return 0;
}
