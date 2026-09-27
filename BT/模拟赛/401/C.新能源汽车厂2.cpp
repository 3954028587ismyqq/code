#include <Auto_preprocess.h>
#include <bits/stdc++.h>
#define __STDC__ 1
#define __cplusplus 201703L
#define __STDC_UTF_16__ 1
#define __STDC_UTF_32__ 1
#define __STDC_HOSTED__ 1
#define _REENTRANT 1
#define AUTO_PREPROCESS_SKIP_CODE 1
#define int long long
using namespace std;



struct node {
	int l, r;           
	long long sa, sb, sab; 
	long long las;      
	long long laa;      
	bool f;             
} t[400005]; 


void update(int pos) {
	t[pos].sa = t[pos * 2].sa + t[pos * 2 + 1].sa; 
	t[pos].sb = t[pos * 2].sb + t[pos * 2 + 1].sb; 
	t[pos].sab = t[pos * 2].sab + t[pos * 2 + 1].sab; 
}


void build(int l, int r, int pos) {
	t[pos].l = l, t[pos].r = r; 
	t[pos].f = 0; 
	if (l == r) { 
		return; 
	}
	int mid = (l + r) / 2; 
	build(l, mid, pos * 2); 
	build(mid + 1, r, pos * 2 + 1); 
}


void pushdown(int pos) {
	if (t[pos].f) { 
		
		t[pos * 2].las = t[pos].las; 
		t[pos * 2].laa = t[pos].laa; 
		t[pos * 2].f = t[pos].f; 
		t[pos * 2].sb = (t[pos * 2].r - t[pos * 2].l + 1) * t[pos].las; 
		t[pos * 2].sab = t[pos * 2].sa * t[pos].las; 
		t[pos * 2].sa = t[pos * 2].sa + (t[pos * 2].r - t[pos * 2].l + 1) * t[pos].laa; 
		t[pos * 2].sab = t[pos * 2].sab + t[pos * 2].sb * t[pos].laa; 
		
		
		t[pos * 2 + 1].las = t[pos].las;
		t[pos * 2 + 1].laa = t[pos].laa;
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


void Set(int pos, int l, int r, int x) {
	if (l > r) return; 
	if (t[pos].l >= l && t[pos].r <= r) { 
		t[pos].las = x; 
		t[pos].f = 1; 
		t[pos].sb = (t[pos].r - t[pos].l + 1) * x; 
		t[pos].sab = t[pos].sa * x; 
		return;
	}
	pushdown(pos); 
	int mid = (t[pos].l + t[pos].r) / 2; 
	if (l <= mid) Set(pos * 2, l, min(mid, r), x); 
	if (r > mid) Set(pos * 2 + 1, max(l, mid + 1), r, x); 
	update(pos); 
}


void Add(int pos, int l, int r, int x) {
	if (l > r) return; 
	if (t[pos].l >= l && t[pos].r <= r) { 
		t[pos].laa += x; 
		t[pos].sa = t[pos].sa + (t[pos].r - t[pos].l + 1) * x; 
		t[pos].sab = t[pos].sab + t[pos].sb * x; 
		return;
	}
	pushdown(pos); 
	int mid = (t[pos].l + t[pos].r) / 2; 
	if (l <= mid) Add(pos * 2, l, min(mid, r), x); 
	if (r > mid) Add(pos * 2 + 1, max(l, mid + 1), r, x); 
	update(pos); 
}

signed main() {
	int n, m;
	cin >> n >> m; 
	build(1, n, 1); 
	for (int i = 1; i <= n; i++) {
		int x, y;
		cin >> x >> y; 
		Set(1, i, i, y); 
		Add(1, i, i, x); 
	}
	for (int i = 1; i <= m; i++) { 
		string opt;
		cin >> opt; 
		if (opt == "Set") {
			int l, r, x;
			cin >> l >> r >> x; 
			Set(1, l, r, x); 
		} else {
			int l, r, x;
			cin >> l >> r >> x; 
			Add(1, l, r, x); 
		}
		cout << t[1].sab << endl; 
	}
	return 0;
}
