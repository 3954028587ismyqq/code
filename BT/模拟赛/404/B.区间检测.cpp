#include <bits/stdc++.h>
using namespace std;

const int MAXN = 1000010;

int n, m;
int a[MAXN], pre[MAXN], mx[MAXN << 2];

const int SZ = 1 << 25;
char buf[SZ], *p1 = buf, *p2 = buf;

inline char gc() {
	if (p1 == p2) {
		p2 = (p1 = buf) + fread(buf, 1, SZ, stdin);
		if (p1 == p2) return EOF;
	}
	return *p1++;
}

inline int read() {
	int x = 0;
	char c = gc();
	while (c < '0' || c > '9') c = gc();
	while (c >= '0' && c <= '9') {
		x = x * 10 + (c ^ 48);
		c = gc();
	}
	return x;
}

void build(int id, int l, int r) {
	if (l == r) {
		mx[id] = pre[l];
		return;
	}
	int mid = (l + r) >> 1;
	build(id << 1, l, mid);
	build(id << 1 | 1, mid + 1, r);
	mx[id] = max(mx[id << 1], mx[id << 1 | 1]);
}

int query(int ql, int qr, int id, int l, int r) {
	if (ql <= l && r <= qr) return mx[id];
	int mid = (l + r) >> 1, ans = 0;
	if (ql <= mid) ans = max(ans, query(ql, qr, id << 1, l, mid));
	if (qr > mid)  ans = max(ans, query(ql, qr, id << 1 | 1, mid + 1, r));
	return ans;
}

int main() {
	n = read();
	m = read();
	for (int i = 1; i <= n; i++) a[i] = read();
	
	vector<int> vals(a + 1, a + n + 1);
	sort(vals.begin(), vals.end());
	vals.erase(unique(vals.begin(), vals.end()), vals.end());
	int k = vals.size();
	vector<int> last(k + 1, 0);
	
	for (int i = 1; i <= n; i++) {
		int v = lower_bound(vals.begin(), vals.end(), a[i]) - vals.begin() + 1;
		pre[i] = last[v];
		last[v] = i;
	}
	
	build(1, 1, n);
	
	while (m--) {
		int l = read();
		int r = read();
		int maxPre = query(l, r, 1, 1, n);
		putchar(maxPre >= l ? '0' : '1');
		putchar('\n');
	}
	return 0;
}
