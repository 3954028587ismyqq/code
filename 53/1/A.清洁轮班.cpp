#include <algorithm>
#include <iostream>
#include <queue>
using namespace std;

const int inf = 0x3fffffff;


int ans;
int n, m, e, mk;
namespace tree {
	int a[350010];
	void build(int id, int l, int r) {
		if (l == r) {
			a[id] = inf;
			return;
		}
		int mid = (l + r) >> 1;
		build(id << 1, l, mid);
		build(id << 1 | 1, mid + 1, r);
		a[id] = min(a[id << 1], a[id << 1 | 1]);
	}
	void update(int id, int l, int r, int k, int x) {
		if (l == r) {
			a[id] = x;
			return;
		}
		int mid = (l + r) >> 1;
		if (k <= mid) update(id << 1, l, mid, k, x);
		else update(id << 1 | 1, mid + 1, r, k, x);
		a[id] = min(a[id << 1], a[id << 1 | 1]);
	}
	int query(int id, int l, int r, int x, int y) {
		if (x <= l && r <= y) {
			return a[id];
		}
		int mid = (l + r) >> 1, res = inf;
		if (y > mid) res = query(id << 1 | 1, mid + 1, r, x, y);
		if (x <= mid) res = min(res, query(id << 1, l, mid, x, y));
		return res;
	}
}
struct p {
	int l;
	int r;
	int w;
} a[10010];
int main() {
	cin >> n >> m >> e;
	mk = e - m + 2;
	tree::build(1, 1, mk);
	for (int i = 1; i <= n; i++) {
		cin >> a[i].l;
		cin >> a[i].r;
		cin >> a[i].w;
		a[i].l -= m - 2;
		a[i].r -= m - 2;
	}
	sort(a + 1, a + n + 1, [](p a, p b) {
		return a.r < b.r;
	});
//	cout << endl;
//	for (int i = 1; i <= n; i++) {
//		printf("%d %d %d\n", a[i].l, a[i].r, a[i].w);
//	}
	ans = inf;
	tree::update(1, 1, mk, 1, 0);
	for (int i = 1; i <= n; i++) {
		int dp = tree::query(1, 1, mk, a[i].r, a[i].r);
		// dp[i]:选取第i个区间,且a[i].l的前面已被覆盖
		dp = min(dp, tree::query(1, 1, mk, a[i].l - 1, a[i].r - 1) + a[i].w);
//		cout << 1;
		tree::update(1, 1, mk, a[i].r, dp);
		if (a[i].r >= mk) ans = min(ans, dp);
//		printf("dp[%d]: %d\n", a[i].r, dp);
	}
//	cout << endl; 
	if (ans == inf) cout << -1;
	else cout << ans;
	return 0;
}
/*
10 0 9
9 9 1
2 6 0
6 8 6
9 9 1
8 9 2
0 7 10
0 7 8
4 8 3
2 5 2
6 6 5
*/
