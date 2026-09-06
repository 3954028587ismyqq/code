#include <iostream>
#include <vector>
#include <queue>
#include <cmath>
using namespace std;


int d[200010];
int k, n, m, q;
int fa[200010];
bool b[200010];
int vis[200010];
int f[200010][20];
vector<int> e[200010];
queue<pair<int, int>> que;
inline int find(int x) {
	if (fa[x] == x) return x;
	else return fa[x] = find(fa[x]);
}
inline void init(int u) {
	vis[u] = -1;
	que.push({u, u});
	while (!que.empty()) {
		auto[u, fa] = que.front();
		que.pop();
		// 已经有一个父亲
		if (f[u][0]) {
			// 后到的父亲一定更深
			f[u][0] = fa;
			d[u] = d[fa] + 1;
			continue;
		}
		f[u][0] = fa;
		d[u] = d[fa] + 1;
		vis[u] = -vis[fa];
		for (int v : e[u]) {
			if (vis[u] == vis[v]) {
				// 存在奇环
				b[find(u)] = true;
				return;
			}
			if (vis[v] && d[v] <= d[u]) continue;
			que.push({v, u});
		}
	}
}
inline int lca(int x, int y) {
	if (d[x] > d[y]) {
		swap(x, y);
	}
	for (int i = k; i >= 0; i--) {
		if (d[f[y][i]] >= d[x]) {
			y = f[y][i];
		}
	}
	if (x == y) {
		return x;
	}
	for (int i = k; i >= 0; i--) {
		if (f[x][i] != f[y][i]) {
			x = f[x][i];
			y = f[y][i];
		}
	}
	return f[x][0];
}
int main() {
	scanf("%d %d %d", &n, &m, &q);
	k = log2(n) + 1;
	for (int i = 1; i <= n; i++) fa[i] = i;
	for (int i = 1; i <= m; i++) {
		int u, v;
		scanf("%d %d", &u, &v);
		e[u].push_back(v);
		e[v].push_back(u);
		u = find(u);
		v = find(v);
		if (u != v) {
			fa[u] = v;
		}
	}
	for (int i = 1; i <= n; i++) {
		if (fa[i] == i) {
			// 将图强行拉成树
			init(i);
		}
	}
	for (int i = 1; (1 << i) <= n; i++) {
		for (int j = 1; j <= n; j++) {
			f[j][i] = f[f[j][i - 1]][i - 1];
		}
	}
	while (q--) {
		int u, v, x;
		int tu, tv, mid, len;
		scanf("%d %d %d", &u, &v, &x);
		tu = find(u);
		tv = find(v);
		if (tu != tv) {
			// 不在同一个连通块
			printf("expand\n");
			continue;
		} else if (b[tu]) {
			// 存在奇环
			printf("tribool\n");
		} else if (u == v && e[u].size() == 0 && x != 0) {
			printf("expand\n");
		} else {
			mid = lca(u, v);
			len = (d[u] - d[mid]) + (d[v] - d[mid]);
			if (abs(len - x) % 2 == 0)
				printf("tribool\n");
			else printf("expand\n");
		}
	}
	return 0;
}
