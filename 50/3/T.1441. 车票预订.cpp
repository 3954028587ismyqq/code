#include <iostream>
using namespace std;


int n, m, s;
int lazy[300010];
int minn[300010];
inline void build(const int& id, const int& l, const int& r) {
	if (l == r) {
		minn[id] = s;
		return;
	}
	int mid = (l + r) >> 1;
	build(id << 1, l, mid);
	build(id << 1 | 1, mid + 1, r);
	minn[id] = min(minn[id << 1], minn[id << 1 | 1]);
}
inline void update(const int& id, const int& l, const int& r, const int& x, const int& y, const int& v) {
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
inline int query(const int& id, const int& l, const int& r, const int& x, const int& y) {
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
	scanf("%d %d %d", &n, &s, &m);
	build(1, 1, n);
	for (int i = 1; i <= m; i++) {
		int d, s, t;
		scanf("%d %d %d", &s, &t, &d);
		if (s == t) {
			printf("YES\n");
			continue;
		}
		if (t < s) swap(s, t);
		if (query(1, 1, n, s, t - 1) < d) {
			printf("NO\n");
		} else {
			printf("YES\n");
			update(1, 1, n, s, t - 1, -d);
		}
	}
	return 0;
}
