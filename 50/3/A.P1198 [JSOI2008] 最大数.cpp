#include<iostream>
#include<cstdlib>
#include<cstdio>
using namespace std;


int64_t t, mod, m, len;
int64_t c[200010 << 2];
void build(int64_t l, int64_t r, int64_t id) {
	c[id] = 0;
	if (l == r) return;
	int64_t mid = (l + r) >> 1;
	build(l, mid, id << 1);
	build(mid + 1, r, id << 1 | 1);
}
void update(int64_t l, int64_t r, int64_t id, int64_t i, int64_t j) {
	if (l == r) {
		c[id] = j;
		return;
	}
	int64_t mid = (l + r) >> 1;
	if (i <= mid) update(l, mid, id << 1, i, j);
	else update(mid + 1, r, id << 1 | 1, i, j);
	c[id] = max(c[id << 1], c[id << 1 | 1]);
}
int64_t query(int64_t l, int64_t r, int64_t id, int64_t i, int64_t j) {
	if (i <= l && r <= j) return c[id];
	int64_t mid = (l + r) >> 1, ret = 0;
	if (i <= mid) ret = max(ret, query(l, mid, id << 1, i, j));
	if (j > mid) ret = max(ret, query(mid + 1, r, id << 1 | 1, i, j));
	return ret;
}
int main () {
	scanf("%lld%lldd", &m, &mod);
	build(1, m, 1);
	for (int64_t b = 1; b <= m; b++) {
		char op;
		int64_t i;
		cin >> op;
		scanf("%lld", &i);
		if (op == 'A') {
			len++;
			update(1, m, 1, len, (i + t) % mod);
		} else {
			t = query(1, m, 1, len - i + 1, len);
			printf("%lld\n", t);
		}
	}
	return 0;
}


