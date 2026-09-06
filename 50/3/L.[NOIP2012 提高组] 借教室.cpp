#include <iostream>
using namespace std;


int n, m;
int a[1000010];
int lazy[4000010];
int minn[4000010];
void build(int id, int l, int r) {
	if (l == r) {
		minn[id] = a[l];
		return;
	}
	int mid = (l + r) >> 1;
	build(id << 1, l, mid);
	build(id << 1 | 1, mid + 1, r);
	minn[id] = min(minn[id << 1], minn[id << 1 | 1]);
}
void update(int id, int l, int r, int x, int y, int v) {
	if (x <= l && r <= y) {
		minn[id] += v;
		lazy[id] += v;
		return;
	}
	lazy[id << 1] += lazy[id];
	minn[id << 1] += lazy[id];
	lazy[id << 1 | 1] += lazy[id];
	minn[id << 1 | 1] += lazy[id];
	int mid = (l + r) >> 1;
	if (x <= mid) update(id << 1, l, mid, x, y, v);
	if (y > mid) update(id << 1 | 1, mid + 1, r, x, y, v);
	minn[id] = min(minn[id << 1], minn[id << 1 | 1]);
}
int query(int id, int l, int r, int x, int y) {
	if (x <= l && r <= y) {
		return minn[id];
	}
	lazy[id << 1] += lazy[id];
	minn[id << 1] += lazy[id];
	lazy[id << 1 | 1] += lazy[id];
	minn[id << 1 | 1] += lazy[id];
	lazy[id] = 0;
	int mid = (l + r) >> 1, res = 0x3fffffff;
	if (x <= mid) res = min(res, query(id << 1, l, mid, x, y));
	if (y > mid) res = min(res, query(id << 1 | 1, mid + 1, r, x, y));
	return res;
}
int main() {
	cin >> n >> m;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
	}
	build(1, 1, n);
//	cout << 0 << ": ";
//	for (int i = 1; i <= n; i++) {
//		cout << query(1, 1, n, i, i) << " ";
//	}
//	cout << endl;
	for (int i = 1; i <= m; i++) {
		int d, s, t;
		cin >> d >> s >> t;
		if (query(1, 1, n, s, t) < d) {
			cout << "-1\n" << i << endl;
			return 0;
		}
		update(1, 1, n, s, t, -d);
//		cout << i << ": ";
//		for (int i = 1; i <= n; i++) {
//			cout << query(1, 1, n, i, i) << " ";
//		}
//		cout << endl;
	}
	cout << 0 << endl;
	return 0;
}
/*
5 10
8 25 28 33 47 
10 5 5
9 3 5
3 4 4
5 1 4
3 3 3
9 5 5
10 4 5
6 1 5
7 1 3
6 3 5
*/
