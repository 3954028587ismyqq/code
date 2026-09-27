#include <bits/stdc++.h>
using namespace std;


struct node {
	int64_t l, r;    
	long long sa, sb, sab; 
	long long las;
	long long laa;
	bool f;
} t[400005];
void update(int64_t pos) {
	t[pos].sa = t[pos * 2].sa + t[pos * 2 + 1].sa; 
	t[pos].sb = t[pos * 2].sb + t[pos * 2 + 1].sb; 
	t[pos].sab = t[pos * 2].sab + t[pos * 2 + 1].sab; 
}
void build(int64_t l, int64_t r, int64_t pos) {
	t[pos].l = l, t[pos].r = r; 
	t[pos].f = 0; 
	if (l == r) { 
		return; 
	}
	int64_t mid = (l + r) / 2; 
	build(l, mid, pos * 2); 
	build(mid + 1, r, pos * 2 + 1); 
}
void pushdown(int64_t pos) {
	if (t[pos].f) { 
		t[pos * 2].las = t[pos].las; 
		t[pos * 2].laa += t[pos].laa; 
		t[pos * 2].f = t[pos].f; 
		t[pos * 2].sb = (t[pos * 2].r - t[pos * 2].l + 1) * t[pos].las; 
		t[pos * 2].sab = t[pos * 2].sa * t[pos].las; 
		t[pos * 2].sa = t[pos * 2].sa + (t[pos * 2].r - t[pos * 2].l + 1) * t[pos].laa; 
		t[pos * 2].sab = t[pos * 2].sab + t[pos * 2].sb * t[pos].laa; 
		t[pos * 2 + 1].las = t[pos].las;
		t[pos * 2 + 1].laa += t[pos].laa;
		t[pos * 2 + 1].f = t[pos].f;
		t[pos * 2 + 1].sb = (t[pos * 2 + 1].r - t[pos * 2 + 1].l + 1) * t[pos].las;
		t[pos * 2 + 1].sab = t[pos * 2 + 1].sa * t[pos].las;
		t[pos * 2 + 1].sa = t[pos * 2 + 1].sa + (t[pos * 2 + 1].r - t[pos * 2 + 1].l + 1) * t[pos].laa;
		t[pos * 2 + 1].sab = t[pos * 2 + 1].sab + t[pos * 2 + 1].sb * t[pos].laa;
		t[pos].f = 0;
		t[pos].las = 0;
		t[pos].laa = 0;
	} else { 
		t[pos * 2].laa += t[pos].laa; 
		t[pos * 2].sa = t[pos * 2].sa + (t[pos * 2].r - t[pos * 2].l + 1) * t[pos].laa; 
		t[pos * 2].sab = t[pos * 2].sab + t[pos * 2].sb * t[pos].laa; 
		t[pos * 2 + 1].laa += t[pos].laa;
		t[pos * 2 + 1].sa = t[pos * 2 + 1].sa + (t[pos * 2 + 1].r - t[pos * 2 + 1].l + 1) * t[pos].laa;
		t[pos * 2 + 1].sab = t[pos * 2 + 1].sab + t[pos * 2 + 1].sb * t[pos].laa;
		t[pos].laa = 0;
	}
}
void Set(int64_t pos, int64_t l, int64_t r, int64_t x) {
	if (l > r) return; 
	if (t[pos].l >= l && t[pos].r <= r) { 
		t[pos].las = x; 
		t[pos].f = 1; 
		t[pos].sb = (t[pos].r - t[pos].l + 1) * x; 
		t[pos].sab = t[pos].sa * x; 
		return;
	}
	pushdown(pos); 
	int64_t mid = (t[pos].l + t[pos].r) / 2; 
	if (l <= mid) Set(pos * 2, l, min(mid, r), x); 
	if (r > mid) Set(pos * 2 + 1, max(l, mid + 1), r, x); 
	update(pos); 
}
void Add(int64_t pos, int64_t l, int64_t r, int64_t x) {
	if (l > r) return; 
	if (t[pos].l >= l && t[pos].r <= r) { 
		t[pos].laa += x; 
		t[pos].sa = t[pos].sa + (t[pos].r - t[pos].l + 1) * x; 
		t[pos].sab = t[pos].sab + t[pos].sb * x; 
		return;
	}
	pushdown(pos); 
	int64_t mid = (t[pos].l + t[pos].r) / 2; 
	if (l <= mid) Add(pos * 2, l, min(mid, r), x); 
	if (r > mid) Add(pos * 2 + 1, max(l, mid + 1), r, x); 
	update(pos); 
}
signed main() {
	int64_t n, m;
	scanf("%lld %lld", &n, &m);
	build(1, n, 1); 
	for (int64_t i = 1; i <= n; i++) {
		int64_t x, y;
		scanf("%lld %lld", &x, &y);
		Set(1, i, i, y); 
		Add(1, i, i, x); 
	}
	for (int64_t i = 1; i <= m; i++) { 
		char opt[100];
		scanf("%s", opt);
		if ((string)opt == "Set") {
			int64_t l, r, x;
			scanf("%lld %lld %lld", &l, &r, &x);
			Set(1, l, r, x); 
		} else {
			int64_t l, r, x;
			scanf("%lld %lld %lld", &l, &r, &x);
			Add(1, l, r, x); 
		}
		printf("%lld\n", t[1].sab);
	}
	return 0;
}
