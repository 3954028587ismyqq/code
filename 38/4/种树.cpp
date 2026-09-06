#include <iostream>
using namespace std;


struct Edge {
	int to, nx;
} eg[200010];
int n, c, hd[100010], dep[100010];
long long w[100010], tot, ans, sum[100010];
inline void addE(int u, int v) {
	eg[++c].nx = hd[u], hd[u] = c, eg[c].to = v;
}
inline void dfs(int u, int fa) {
	for (int i = hd[u]; i; i = eg[i].nx) {
		int v = eg[i].to;
		if (v == fa)
			continue;
		dep[v] = dep[u] + 1;
		dfs(v, u);
		sum[u] += sum[v];
	}
	sum[u] += w[u];
	tot += w[u] * dep[u];
}
inline void solve(int u, int fa, long long w) {
	ans = std::min(ans, w);
	for (int i = hd[u]; i; i = eg[i].nx) {
		int v = eg[i].to;
		if (v == fa) continue;
		solve(v, u, w + sum[1] - (sum[v] << 1));
	}
}
int main() {
	scanf("%d", &n);
	for (int i = 1; i <= n; i++)
		scanf("%lld", w + i);
	for (int i = 1, u, v; i < n; i++) {
		scanf("%d%d", &u, &v);
		addE(u, v), addE(v, u);
	}
	ans = 1LL << 60;
	dfs(1, 0);
	solve(1, 0, tot);
	printf("%lld", ans);
	return 0;
}
