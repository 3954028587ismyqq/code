#include <iostream>
#include <vector>
using namespace std;


int n, m, ans;
int w[100010];
int fa[100010];
int siz[100010];
int son[100010];
int top[100010];
int dep[100010];
vector<int> e[100010];
void dfs(int x, int f) {
	siz[x] = 1;
	for (int y : e[x]) {
		if (y == f)continue;
		fa[y] = x;
		dep[y] = dep[x] + 1;
		dfs(y, x);
		if (siz[y] > siz[son[x]]) son[x] = y; //x的重儿子
		siz[x] += siz[y];
	}
}
void dfs(int x, int y, int f) {
	top[x] = y;
	if (son[x])dfs(son[x], y, x);
	for (int y : e[x]) {
		if (y == f)continue;
		if (y == son[x])continue;
		dfs(y, y, x);
	}
}
void fun(int u, int fa) {
	for (int v : e[u]) {
		if (v == fa) continue;
		fun(v, u);
		w[u] += w[v];
	}
}
int lca(int x, int y) {
	while (top[x] != top[y]) {
		if (dep[top[x]] < dep[top[y]])swap(x, y);
		x = fa[top[x]];
	}
	if (dep[x] < dep[y]) return x;
	return y;
}
int main() {
	cin >> n >> m;
	for (int i = 1; i <= n - 1; i++) {
		int u, v;
		cin >> u >> v;
		e[u].push_back(v);
		e[v].push_back(u);
	}
	dfs(1, -1);
	dfs(1, -1, -1);
	for (int i = 1; i <= m; i++) {
		int u, v, k;
		cin >> u >> v;
		k = lca(u, v);
		w[u]++, w[k]--;
		w[v]++, w[k]--;
	}
	fun(1, -1);
	ans = 0;
	for (int i = 2; i <= n; i++) {
		if (w[i] == 0) {
			ans += m;
//			cout << m << "\n";
		} else if (w[i] == 1) {
			ans++;
//			cout << 1 << "\n";
		}
	}
	cout << ans << endl;
	return 0;
}

