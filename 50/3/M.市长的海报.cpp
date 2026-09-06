#include <algorithm>
#include <iostream>
#include <cstring>
#include <cstdio>
using namespace std;


int t, n, tot, ans;
int f[80010];
int a[20010];
int b[20010];
int s[40010];
bool vis[20010];
void insert(int id, int l, int r, int x, int y, int v) {
	if (y < l || r < x)return;
	if (x <= l && r <= y) {
		f[id] = v;
		return;
	}
	if (f[id] != 0) {
		f[id << 1] = f[id << 1 | 1] = f[id];
		f[id] = 0;
	}
	int mid = (l + r) >> 1;
	insert(id << 1, l, mid, x, y, v);
	insert(id << 1 | 1, mid + 1, r, x, y, v);
}
void sum(int id, int l, int r) {
	if (f[id] != 0) {
		if (vis[f[id]] == false) {
			vis[f[id]] = true;
			ans++;
		}
		return;
	}
	if (l == r)return;
	int mid = (l + r) >> 1;
	sum(id << 1, l, mid);
	sum(id << 1 | 1, mid + 1, r);
}
int main() {
	scanf("%d", &t);
	for (int j = 1; j <= t; j++) {
		memset(f, 0, sizeof(f));
		memset(vis, false, sizeof(vis));
		tot = 0;
		ans = 0;
		scanf("%d", &n);
		for (int i = 1; i <= n; i++) {
			scanf("%d%d", &a[i], &b[i]);
			s[++tot] = a[i];
			s[++tot] = b[i];
		}
		sort(s + 1, s + tot + 1);
		tot = unique(s + 1, s + tot + 1) - s - 1;
		int l, r;
		for (int i = 1; i <= n; i++) {
			l = lower_bound(s + 1, s + tot + 1, a[i]) - s;
			r = lower_bound(s + 1, s + tot + 1, b[i]) - s;
			insert(1, 1, tot, l, r, i);
		}
		sum(1, 1, tot);
		printf("%d\n", ans);
	}
	return 0;
}
