#include <iostream>
using namespace std;

const int maxn = 110;

int a[maxn];
int minv[maxn << 2];
inline void pushup(const int& id) {
	minv[id] = min(minv[id << 1], minv[id << 1 | 1]);
}
void build(int l, int r, int id = 1) {
	if (l == r) {
		minv[id] = a[l];
		return;
	}
	int mid = (l + r) >> 1;
	build(l, mid, id << 1);
	build(mid + 1, r, id << 1 | 1);
}
void update(int l, int r, int i, int v, int id = 1) {
	if (l == r) {
		minv[id] = v;
		return;
	}
	int mid = (l + r) >> 1;
	if (i <= mid) update(l, mid, i, v, id << 1);
	else update(mid + 1, r, i, v, id << 1 | 1);
	pushup(id);
}
int query(int l, int r, int x, int y, int id = 1) {
	if (x <= l && r <= y) return minv[id];
	int mid = (l + r) >> 1;
	int ans = 0x3fffffff;
	if (x <= mid) ans = min(ans, query(l, mid, x, y, id << 1));
	if (y > mid) ans = min(ans, query(mid + 1, r, x, y, id << 1 | 1));
	return ans;
}
int n;
int main() {
	cin >> n;
	for (int i = 1; i <= n; ++i) {
		cin >> a[i];
	}
	build(1, n);
	int p;
	cin >> p;
	for (int i = 0; i < p; ++i) {
		int x, v;
		cin >> x >> v;
		update(1, n, x, v);
	}
	cin >> p;
	for (int i = 0; i < p; ++i) {
		int l, r;
		cin >> l >> r;
		cout << query(1, n, l, r) << endl;
	}
	return 0;
}

