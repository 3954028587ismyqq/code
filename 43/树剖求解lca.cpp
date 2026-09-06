#include <iostream>
#include <vector>
using namespace std;

const int maxn = 5e5 + 10;


int n, q, rt;
vector<int> e[maxn];
int fa[maxn], siz[maxn];
int son[maxn], top[maxn], dep[maxn];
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
int lca(int x, int y) {
	while (top[x] != top[y]) {
		if (dep[top[x]] < dep[top[y]])swap(x, y);
		x = fa[top[x]];
	}
	if (dep[x] < dep[y]) return x;
	return y;
}
int main() {
	cin >> n >> q >> rt;
	for (int i = 1; i <= n - 1; i++) {
		int u, v;
		cin >> u >> v;
		e[u].push_back(v);
		e[v].push_back(u);
	}
	dfs(rt, -1);
	dfs(rt, -1, -1);
	for (int i = 1; i <= q; i++) {
		int u, v;
		cin >> u >> v;
		cout << lca(u, v) << "\n";
	}
	return 0;
}

