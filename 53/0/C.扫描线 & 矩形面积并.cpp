#include <algorithm>
#include <iostream>
#define fr(i, x, y) for (int i = (x); i <= (y); i ++)
#define int long long
#define ls(p) (p << 1)
#define rs(p) (p << 1 | 1)
using namespace std;


const int N = 1e5 + 22;
int n, ans, m;
int x[N << 1];
struct Segment {
	int x1, x2;
	int y;
	int opt;
} seg[N << 1];
int tr[N << 4];
int len[N << 4];
int f(int i) {
	return lower_bound(x + 1, x + 1 + m, i) - x;
}
bool cmp(Segment x, Segment y) {
	return x.y < y.y || (x.y == y.y && x.opt > y.opt);
}
void pushup(int l, int r, int p) {
	if (tr[p]) len[p] = x[r + 1] - x[l];
	else if (l == r) len[p] = 0;
	else len[p] = len[ls(p)] + len[rs(p)];
}
void update(int l, int r, int p, int x, int y, int k) {
	if (x <= l && r <= y) {
		tr[p] += k, pushup(l, r, p);
		return;
	}
	int mid = (l + r) >> 1;
	if (x <= mid) update(l, mid, ls(p), x, y, k);
	if (y > mid) update(mid + 1, r, rs(p), x, y, k);
	pushup(l, r, p);
}
signed main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		int x1, x2, y1, y2;
		cin >> x1 >> y1 >> x2 >> y2;
		seg[i] = {x1, x2, y1, 1}, seg[i + n] = {x1, x2, y2, -1};
		x[i] = x1, x[i + n] = x2;
	}
	sort(x + 1, x + 1 + n * 2);
	m = unique(x + 1, x + 1 + n * 2) - x - 1;
	sort(seg + 1, seg + 1 + n * 2, cmp);
	update(1, m - 1, 1, f(seg[1].x1), f(seg[1].x2) - 1, seg[1].opt);
	for (int i = 2; i <= n << 1; i++) {
		ans += (seg[i].y - seg[i - 1].y) * len[1];
		update(1, m - 1, 1, f(seg[i].x1), f(seg[i].x2) - 1, seg[i].opt);
	}
	cout << ans << "\n";
	return 0;
}

