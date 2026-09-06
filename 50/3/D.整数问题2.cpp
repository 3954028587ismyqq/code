#include <iostream>
#include <numeric>
using namespace std;


struct p {
	int64_t sum;
	int64_t gcd;
	p():sum(0), gcd(0){}
};
int n, m;
p c[2000010];
int64_t a[500010];
void pushup(p& x, const p& a, const p& b) {
	x.sum = a.sum + b.sum;
	x.gcd = gcd(a.gcd, b.gcd);
}
void build(int id, int l, int r) {
	if (l == r) {
		c[id].sum = a[l] - a[l - 1];
		c[id].gcd = c[id].sum;
		return;
	}
	int mid = (l + r) >> 1;
	build(id << 1, l, mid);
	build(id << 1 | 1, mid + 1, r);
	pushup(c[id], c[id << 1], c[id << 1 | 1]);
}
void build() {
	build(1, 1, n);
}
void update(int id, int l, int r, const int& k, const int64_t& v) {
	if (l == r && l == k) {
		c[id].sum += v;
		c[id].gcd = c[id].sum;
		return;
	}
	int mid = (l + r) >> 1;
	if (k <= mid) update(id << 1, l, mid, k, v);
	else update(id << 1 | 1, mid + 1, r, k, v);
	pushup(c[id], c[id << 1], c[id << 1 | 1]);
}
void update(const int& k, const int64_t& v) {
	update(1, 1, n, k, v);
}
p query(int id, int l, int r, const int& x, const int64_t& y) {
	if (x <= l && r <= y) {
		return c[id];
	}
	p a, b, result;
	int mid = (l + r) >> 1;
	if (x <= mid) a = query(id << 1, l, mid, x, y);
	if (x >= mid + 1) b = query(id << 1 | 1, mid + 1, r, x, y);
	pushup(result, a, b);
	return result;
}
p query(const int& x, const int64_t& y) {
	return query(1, 1, n, x, y);
}
int main() {
	cin >> n >> m;
	for (int i = 1; i <= n; i++) cin >> a[i];
	build();
	//	for (int i = 1; i <= n; i++) {
	//		cout << query(1, i).sum << " "\
	//				<< query(1, i).gcd << endl;
	//	}
	//	cout << endl;
	while (m--) {
		char op;
		int64_t l, r, d;
		cin >> op >> l >> r;
		if (op == 'C') {
			cin >> d;
			update(l, d);
			if (r + 1 <= n) {
				update(r + 1, -d);
			}
		}
		if (op == 'Q') {
			if (l == r) cout << query(1, l).sum << endl;
			else cout << gcd(query(1, l).sum, query(l + 1, r).gcd) << endl;
		}
	}
	return 0;
}
