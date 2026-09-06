#include <iostream>
#include <vector>
#define pii
#define mkpr make_pair
#define fi first
#define se second
using namespace std;

const int D = 3e5;


int n, m;
int w[300010];
int d[300010];
int ans[300010];
int dep[300010];
int c[2][600010];
int f[300010][25];
vector<int> g[300010];
vector<pair<int, int>> add[300010];
vector<pair<int, int>> del[300010];
void dfs(int u, int fa) {
	f[u][0] = fa;
	dep[u] = dep[fa] + 1;
	for (int v : g[u]) {
		if (v == fa) continue ;
		dfs(v, u);
	}
}
int lca(int u, int v) {
	if (dep[u] < dep[v]) swap(u, v);
	for (int i = 21; i >= 0; i--) {
		if (dep[f[u][i]] >= dep[v]) {
			u = f[u][i];
		}
	}
	if (u == v) return u;
	for (int i = 21; i >= 0; i--) {
		if (f[u][i] != f[v][i]) {
			u = f[u][i];
			v = f[v][i];
		}
	}
	return f[u][0];
}
void dfs2(int u) {
	int pre1 = c[0][w[u] + dep[u] + D];
	int pre2 = c[1][w[u] - dep[u] + D];
	for (auto&[x, y] : add[u]) ++c[x][y + D];
	for (auto&[x, y] : del[u]) --c[x][y + D];
	for (int v : g[u]) {
		if (v == f[u][0]) continue ;
		dfs2(v);
	}
	ans[u] = c[0][w[u] + dep[u] + D] - pre1;
	ans[u] += c[1][w[u] - dep[u] + D] - pre2;
}
int main() {
	cin >> n >> m;
	for (int i = 1; i < n; i++) {
		int u, v;
		cin >> u >> v;
		g[u].push_back(v), g[v].push_back(u);
	}
	for (int i = 1; i <= n; i++) cin >> w[i];
	dfs(1, 0);
	for (int j = 1; j <= 21; j++) {
		for (int i = 1; i <= n; i++) {
			f[i][j] = f[f[i][j - 1]][j - 1];
		}
	}
	for (int i = 1; i <= m; i++) {
		int u, v;
		cin >> u >> v;
		int k = lca(u, v);
		add[u].emplace_back(0, dep[u]);
		del[f[k][0]].emplace_back(0, dep[u]);
		add[v].emplace_back(1, dep[u] - 2 * dep[k]);
		del[k].emplace_back(1, dep[u] - 2 * dep[k]);
	}
	dfs2(1);
	for (int i = 1; i <= n; i++) cout << ans[i] << ' ';
	return 0;
}

