#include <iostream>
#include <numeric>
using namespace std ;


struct node {
	int64_t sum, d;
};
int n, m ;
int64_t a[500010];
node tree[2000010];
void pushup(node& u, node& l, node& r) {
	u.sum = l.sum + r.sum ;
	u.d = gcd (l.d, r.d) ;
}
void build(int64_t id, int64_t l, int64_t r) {
	if (l == r) {
		int64_t b = a[r] - a[r - 1] ;
		tree[id] = node{b, b};
	} else {
		int64_t mid = (l + r) >> 1 ;
		build(id << 1, l, mid) ;
		build(id << 1 | 1, mid + 1, r) ;
		pushup(tree[id], tree[id << 1], tree[id << 1 | 1]) ;
	}
}

void update(int64_t id, int64_t l, int64_t r, int64_t x, int64_t v) {
	if (l == x && r == x) {
		int64_t b = tree[id].sum + v;
		tree[id] = node{b, b};
	} else {
		int64_t mid = (l + r) >> 1 ;
		if (x <= mid) update(id << 1, l, mid, x, v);
		else update(id << 1 | 1, mid + 1, r, x, v);
		pushup(tree[id], tree[id << 1], tree[id << 1 | 1]) ;
	}
}
node query(int64_t id, int64_t l, int64_t r, int64_t x, int64_t y) {
	if (l >= x && r <= y) return tree[id] ;
	int64_t mid = (l + r) >> 1 ;
	if (x <= mid) return query(id << 1, l, mid, x, y);
	if (y > mid) return query(id << 1 | 1, mid + 1, r, x, y);
	node left = query(id << 1, l, mid, x, y);
	node right = query(id << 1 | 1, mid + 1, r, x, y);
	node res;
	pushup (res, left, right);
	return res;
}

int main () {
	cin >> n >> m;
	for (int64_t i = 1; i <= n; i ++) {
		cin >> a[i];
	}
	build (1, 1, n);
	while (m--) {
		int64_t l, r;
		char c;
		cin >> c >> l >> r;
		if (c == 'Q') {
			node left = query (1, 1, n, 1, l);
			node right{0, 0};
			if (l + 1 <= r) right = query (1, 1, n, l + 1, r);
			cout << abs(gcd(left.sum, right.d)) << "\n";
		} else {
			int64_t d ;
			cin >> d;
			update (1, 1, n, l, d);
			if (r + 1 <= n) {
				update(1, 1, n, r + 1, -d);
			}
		}
	}
	return 0 ;
}
