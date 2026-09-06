#include <iostream>
using namespace std;


int64_t n, p, m;
int64_t a[100010];
int64_t len[400010];
int64_t sum[400010];
int64_t add[400010];
int64_t mul[400010];
void build(int64_t id, int64_t l, int64_t r) {
	if (l == r) {
		add[id] = 0;
		mul[id] = 1;
		len[id] = 1;
		sum[id] = a[l];
		return;
	}
	int64_t mid = (l + r) >> 1;
	build(id << 1, l, mid);
	build(id << 1 | 1, mid + 1, r);
	len[id] = len[id << 1] + len[id << 1 | 1];
	sum[id] = (sum[id << 1] + sum[id << 1 | 1]) % p;
	mul[id] = 1;
}
void pushdown(int64_t id, int64_t l, int64_t r) {
	sum[l] = (sum[l] * mul[id]) % p;
	sum[r] = (sum[r] * mul[id]) % p;
	mul[l] = (mul[l] * mul[id]) % p;
	mul[r] = (mul[r] * mul[id]) % p;
	add[l] = (add[l] * mul[id]) % p;
	add[r] = (add[r] * mul[id]) % p;
	mul[id] = 1;
	sum[l] = (sum[l] + add[id] * len[l]) % p;
	sum[r] = (sum[r] + add[id] * len[r]) % p;
	add[l] = (add[l] + add[id]) % p;
	add[r] = (add[r] + add[id]) % p;
	add[id] = 0;
}
void update_add(int64_t id, int64_t l, int64_t r, int64_t x, int64_t y, int64_t v) {
	if (x <= l && r <= y) {
		add[id] = (add[id] + v) % p;
		sum[id] = (sum[id] + len[id] * v) % p;
		return;
	}
	int64_t mid = (l + r) >> 1;
	pushdown(id, id << 1, id << 1 | 1);
	if (x <= mid) update_add(id << 1, l, mid, x, y, v);
	if (y > mid) update_add(id << 1 | 1, mid + 1, r, x, y, v);
	sum[id] = (sum[id << 1] + sum[id << 1 | 1]) % p;
}
void update_mul(int64_t id, int64_t l, int64_t r, int64_t x, int64_t y, int64_t v) {
	if (x <= l && r <= y) {
		mul[id] = (mul[id] * v) % p;
		add[id] = (add[id] * v) % p;
		sum[id] = (sum[id] * v) % p;
		return;
	}
	int64_t mid = (l + r) >> 1;
	pushdown(id, id << 1, id << 1 | 1);
	if (x <= mid) update_mul(id << 1, l, mid, x, y, v);
	if (y > mid) update_mul(id << 1 | 1, mid + 1, r, x, y, v);
	sum[id] = (sum[id << 1] + sum[id << 1 | 1]) % p;
}
int64_t query(int64_t id, int64_t l, int64_t r, int64_t x, int64_t y) {
	if (x <= l && r <= y) {
		return sum[id];
	}
	int64_t mid = (l + r) >> 1, res = 0;
	pushdown(id, id << 1, id << 1 | 1);
	if (x <= mid) res += query(id << 1, l, mid, x, y);
	if (y > mid) res += query(id << 1 | 1, mid + 1, r, x, y);
	return res % p;
}
void build() {
	build(1, 1, n);
}
void update_add(int64_t x, int64_t y, int64_t v) {
	update_add(1, 1, n, x, y, v);
}
void update_mul(int64_t x, int64_t y, int64_t v) {
	update_mul(1, 1, n, x, y, v);
}
int64_t query(int64_t x, int64_t y) {
	return query(1, 1, n, x, y);
}
int main() {
	cin >> n >> p;
	for (int64_t i = 1; i <= n; i++) {
		cin >> a[i];
	}
	build();
//	for (int64_t i = 1; i <= n; i++) {
//		cout << query(i, i) << " ";
//	}
//	cout << endl;
	cin >> m;
	while (m--) {
		int64_t op, l, r, c;
		cin >> op >> l >> r;
		if (op == 1) {
			cin >> c;
			update_mul(l, r, c);
		}
		if (op == 2) {
			cin >> c;
			update_add(l, r, c);
		}
		if (op == 3) {
			cout << query(l, r) << endl;
		}
//		for (int64_t i = 1; i <= n; i++) {
//			cout << query(i, i) << " ";
//		}
//		cout << endl;
	}
	return 0;
}
