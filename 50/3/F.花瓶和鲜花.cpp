#include <iostream>
using namespace std;


int64_t t, n, m;
int64_t sum[200010];
int64_t alt[200010]; // 覆盖标记, -1表示没有标记
int64_t len[200010];
void build(int64_t id, int64_t l, int64_t r) {
	alt[id] = -1;
	len[id] = r - l + 1;
	if (l == r) {
		sum[id] = 0;
		return;
	}
	int64_t mid = (l + r) >> 1;
	build(id << 1, l, mid);
	build(id << 1 | 1, mid + 1, r);
	sum[id] = sum[id << 1] + sum[id << 1 | 1];
}
void pushdown(int64_t i, int64_t l, int64_t r) {
	alt[l] = alt[r] = alt[i];
	sum[l] = len[l] * alt[i];
	sum[r] = len[r] * alt[i];
	alt[i] = -1;
}
void update(int64_t id, int64_t l, int64_t r, int64_t x, int64_t y, int64_t v) {
	if (x <= l && r <= y) {
		sum[id] = len[id] * v;
		alt[id] = v;
		return;
	}
	int64_t mid = (l + r) >> 1;
	if (alt[id] != -1) {
		pushdown(id, id << 1, id << 1 | 1);
	}
	if (x <= mid) update(id << 1, l, mid, x, y, v);
	if (y > mid) update(id << 1 | 1, mid + 1, r, x, y, v);
	sum[id] = sum[id << 1] + sum[id << 1 | 1];
}
int64_t query(int64_t id, int64_t l, int64_t r, int64_t x, int64_t y) {
	if (x <= l && r <= y) {
		return sum[id];
	}
	int64_t mid = (l + r) >> 1, res = 0;
	if (alt[id] != -1) {
		pushdown(id, id << 1, id << 1 | 1);
	}
	if (x <= mid) res += query(id << 1, l, mid, x, y);
	if (y > mid) res += query(id << 1 | 1, mid + 1, r, x, y);
	return res;
}
void build() {
	return build(1, 1, n);
}
void update(int64_t x, int64_t y, int64_t v) {
	return update(1, 1, n, x, y, v);
}
int64_t query(int64_t x, int64_t y) {
	return query(1, 1, n, x, y);
}
int64_t find(int64_t s, int64_t k) {
	int64_t l = s, r = n, mid;
	int64_t ans = 0;
	while (l <= r) {
		mid = (l + r) >> 1;
		int64_t t = (mid - s + 1) - query(s, mid);
		if (t >= k) {
			ans = mid;
			r = mid - 1;
		} else {
			l = mid + 1;
		}
	}
	return ans;
}
int main() {
	scanf("%lld", &t);
	while (t--) {
		scanf("%lld%lld", &n, &m);
		build();
		while (m--) {
			int64_t op;
			scanf("%lld", &op);
			if (op == 1) {
				int64_t a, f;
				scanf("%lld%lld", &a, &f);
				a++;
				int64_t t = n - a + 1 - query(a, n);
				if (t == 0) {
					printf("Can not put any one.\n");
				} else {
					int64_t st, en;
					st = find(a, 1);
					en = find(a, min(t, f));
					printf("%lld %lld\n", st - 1, en - 1);
					update(a, en, 1);
				}
			} else {
				int64_t l, r;
				scanf("%lld%lld", &l, &r);
				l++, r++;
				printf("%lld\n", query(l, r));
				update(l, r, 0);
			}
		}
		printf("\n");
	}
	return 0;
}
