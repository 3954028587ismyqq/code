#include <algorithm>
#include <iostream>
using namespace std;


namespace tree {
	int c[40010];
	void update(int id, int l, int r, int x, int y) {
		if (l == r) {
			c[id] = y;
			return;
		}
		int mid = (l + r) >> 1;
		if (x <= mid) update(id << 1, l, mid, x, y);
		else update(id << 1 | 1, mid + 1, r, x, y);
		c[id] = max(c[id << 1], c[id << 1 | 1]);
	}
	int query(int id, int l, int r, int x, int y) {
		if (x > y) return 0;
		if (x <= l && r <= y) {
			return c[id];
		}
		int mid = (l + r) >> 1, res = 0;
		if (y > mid) res = query(id << 1 | 1, mid + 1, r, x, y);
		if (x <= mid) res = max(res, query(id << 1, l, mid, x, y));
		return res;
	}
}
int n;
int a[10010];
int id[10010];
int dp[10010];
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
		id[i] = i;
	}
	sort(id + 1, id + n + 1, [&](int i, int j) {
		if (a[i] != a[j]) return a[i] < a[j];
		return i > j;
	});
	for (int i = 1; i <= n; i++) {
		int j = id[i];
		dp[i] = tree::query(1, 1, n, 1, j - 1) + 1;
		tree::update(1, 1, n, j, dp[i]);
	}
	cout << tree::query(1, 1, n, 1, n) << endl;
	return 0;
}
