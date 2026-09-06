#include <iostream>
using namespace std;


int n;
int a[100010];
int maxn[400010];
void build(int id, int l, int r) {
	if (l == r) {
		maxn[id] = a[l];
		return;
	}
	int mid = (l + r) >> 1;
	build(id << 1, l, mid);
	build(id << 1 | 1, mid + 1, r);
	maxn[id] = max(maxn[id << 1], maxn[id << 1 | 1]);
}
void update(int id, int l, int r, int k, int x) {
	if (l == r) {
		maxn[id] += x;
		return;
	}
	int mid = (l + r) >> 1;
	if (mid < k) update(id << 1 | 1, mid + 1, r, k, x);
	else update(id << 1, l, mid, k, x);
	maxn[id] = max(maxn[id << 1], maxn[id << 1 | 1]);
}
int query(int id, int l, int r, int x, int y) {
	if (x <= l && r <= y) return maxn[id];
	int mid = (l + r) >> 1, ret = 0;
	if (x <= mid) ret = max(ret, query(id << 1, l, mid, x, y));
	if (mid < y) ret = max(ret, query(id << 1 | 1, mid + 1, r, x, y));
	return ret;
}
int main() {
	return 0;
}
