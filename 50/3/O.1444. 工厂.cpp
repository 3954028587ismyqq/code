#include <iostream>
#include <cstdio>
using namespace std;


struct node {
	int64_t sa;
	int64_t sb;
	int64_t aa;
	int64_t ab;
	int64_t sum;
} t[400010];
char ch[10];
int64_t a[400010];
int64_t b[400010];
int64_t n, m, l, r, x;
void build(int64_t id, int64_t l, int64_t r) {
	if (l == r) {
		t[id].sa = a[l];
		t[id].sb = b[l];
		t[id].sum = t[id].sa * t[id].sb;
		return;
	}
	int64_t mid = (l + r) >> 1;
	build(id << 1, l, mid);
	build(id << 1 | 1, mid + 1, r);
	t[id].sa = t[id << 1].sa + t[id << 1 | 1].sa;
	t[id].sb = t[id << 1].sb + t[id << 1 | 1].sb;
	t[id].sum = t[id << 1].sum + t[id << 1 | 1].sum;
}
void settag(int64_t id, int64_t l, int64_t r, int64_t v) {
	t[id].ab = v;
	t[id].sb = (r - l + 1) * v;
	t[id].sum = v * t[id].sa;
}
void addtag(int64_t id, int64_t l, int64_t r, int64_t v) {
	t[id].aa += v;
	t[id].sum += t[id].sb * v;
	t[id].sa += (r - l + 1) * v;
}
void pushdown(int64_t id, int64_t l, int64_t r) {
	int64_t mid = (l + r) >> 1;
	if (t[id].ab != 0) {
		settag(id << 1, l, mid, t[id].ab);
		settag(id << 1 | 1, mid + 1, r, t[id].ab);
		t[id].ab = 0;
	}
	if (t[id].aa != 0) {
		addtag(id << 1, l, mid, t[id].aa);
		addtag(id << 1 | 1, mid + 1, r, t[id].aa);
		t[id].aa = 0;
	}
}
void set(int64_t id, int64_t l, int64_t r, int64_t x, int64_t y, int64_t v) {
	if (y < l || r < x)return;
	if (x <= l && r <= y) {
		settag(id, l, r, v);
		return ;
	}
	pushdown(id, l, r);
	int64_t mid = (l + r) >> 1;
	set(id << 1, l, mid, x, y, v);
	set(id << 1 | 1, mid + 1, r, x, y, v);
	t[id].sb = t[id << 1].sb + t[id << 1 | 1].sb;
	t[id].sum = t[id << 1].sum + t[id << 1 | 1].sum;
}
void add(int64_t id, int64_t l, int64_t r, int64_t x, int64_t y, int64_t v) {
	if (y < l || r < x)return;
	if (x <= l && r <= y) {
		addtag(id, l, r, v);
		return;
	}
	pushdown(id, l, r);
	int64_t mid = (l + r) >> 1;
	add(id << 1, l, mid, x, y, v);
	add(id << 1 | 1, mid + 1, r, x, y, v);
	t[id].sa = t[id << 1].sa + t[id << 1 | 1].sa;
	t[id].sum = t[id * 2].sum + t[id << 1 | 1].sum;
}
int main() {
	scanf("%lld %lld", &n, &m);
	for (int64_t i = 1; i <= n; i++) {
		scanf("%lld %lld", &a[i], &b[i]);
	}
	build(1, 1, n);
	for (int64_t i = 1; i <= m; i++) {
		scanf("%s%lld%lld%lld", ch, &l, &r, &x);
		if (ch[0] == 'S') {
			set(1, 1, n, l, r, x);
		} else {
			add(1, 1, n, l, r, x);
		}
		printf("%lld\n", t[1].sum);
	}
}

