#include <iostream>
using namespace std;


int maxv[800010];
inline void pushup(const int& id) {
	maxv[id] = max(maxv[id << 1], maxv[id << 1 | 1]);
}
void build(int l, int r, int id = 1) {
	if (l == r) {
		maxv[id] = 0;
		return;
	}
	int mid = (l + r) >> 1;
	build(l, mid, id << 1);
	build(mid + 1, r, id << 1 | 1);
}
void update(int l, int r, int i, int v, int id = 1) {
	if (l == r) {
		maxv[id] = v;
		return;
	}
	int mid = (l + r) >> 1;
	if (i <= mid) update(l, mid, i, v, id << 1);
	else update(mid + 1, r, i, v, id << 1 | 1);
	pushup(id);
}
int query(int l, int r, int x, int y, int id = 1) {
	if (x <= l && r <= y) return maxv[id];
	int mid = (l + r) >> 1;
	int ans = 0;
	if (x <= mid) ans = max(ans, query(l, mid, x, y, id << 1));
	if (y > mid) ans = max(ans, query(mid + 1, r, x, y, id << 1 | 1));
	return ans;
}
char op;
int l, t, tot, a;
int n = 1e5, m, p;
int main() {
	build(1, n);
	cin >> m >> p;
	tot = a = 0;
	while (m--) {
		cin >> op;
		if (op == 'A') {
//			cout << 1;
			tot++;
//			cout << 1;
			cin >> t;
//			cout << 1;
			update(1, n, tot, (a + t) % p);
//			cout << 1;
		} else {
			cin >> l;
			a = query(1, n, tot - l + 1, tot);
			cout << a << endl;
		}
	}
	return 0;
}

