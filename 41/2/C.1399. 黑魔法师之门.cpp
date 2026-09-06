#include<bits/stdc++.h>
using namespace std;

const int MOD = 1e9 + 9;


int n, m;
int fa[200005], ans;
void init() {
	for (int i = 1; i <= n; i++) {
		fa[i] = i;
	}
}
int get(int x) {
	if (x == fa[x]) return x;
	return fa[x] = get(fa[x]);
}
void merge(int x, int y) {
	x = get(x), y = get(y);
	if (x != y) {
		fa[y] = x;
	} else {
		ans = (ans * 2 + 1) % MOD;
	}
}
int main() {
	scanf("%d%d", &n, &m);
	init();
	for (int i = 1; i <= m; i++) {
		int a, b;
		scanf("%d%d", &a, &b);
		merge(a, b);
		printf("%d\n", ans);
	}
	return 0;
}

