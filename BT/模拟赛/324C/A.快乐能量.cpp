#include <iostream>
#include <vector>
#include <queue>
#include <cmath>
using namespace std;

bool output = 0;


int k;
int n, m, q;
int d[200010];
int fa[200010];
bool b[200010];
int vis[200010];
int f[200010][20];
vector<int> e[200010];
queue<pair<int, int>> que;
inline int find(int x) {
//	if (output)
//		printf("%d fa:%d\n", x, fa[x]);
	if (fa[x] == x) return x;
	else return fa[x] = find(fa[x]);
}
void init(int u) {
	vis[u] = -1;
	que.push({u, u});
	while (!que.empty()) {
		auto[u, fa] = que.front();
		que.pop();
//		printf("u:%d  fa:%d\n", u, fa);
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
int lca(int x, int y) {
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
	cin >> n >> m >> q;
	k = log2(n) + 1;
	for (int i = 1; i <= n; i++) {
		fa[i] = i;
	}
	for (int i = 1; i <= m; i++) {
		int u, v;
		cin >> u >> v;
		e[u].push_back(v);
		e[v].push_back(u);
		u = find(u);
		v = find(v);
		if (u != v) {
			fa[u] = v;
		}
	}
//	printf("init:\n");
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
//	for (int i = 0; (1 << i) <= n; i++) {
//		for (int j = 1; j <= n; j++) {
//			cout << f[j][i] << " ";
//		}
//		cout << endl;
//	}
//	cout << endl;
//	cout << "fa: ";
//	for (int i = 1; i <= n; i++) {
//		cout << fa[i] << " ";
//	}
//	cout << "\n";
	while (q--) {
		int u, v, x;
		int tu, tv, mid, len;
		cin >> u >> v >> x;
		output = 1;
		tu = find(u);
		tv = find(v);
//		printf("tu:%d   tv:%d\n", tu, tv);
		// 不在同一个连通块
		if (tu != tv) {
			cout << "expand" << endl;
			continue;
		}
		// 存在奇环
		if (b[tu]) {
			cout << "tribool" << endl;
			continue;
		}
		mid = lca(u, v);
		len = (d[u] - d[mid]) + (d[v] - d[mid]);
//		printf("mid:%d\nlen:\n\tmid->u:%d\n\tmid->v:%d\n\tsum:%d\n",
//			mid, d[u] - d[mid], d[v] - d[mid], len);
		if (abs(len - x) % 2 == 0) {
			cout << "tribool" << endl;
		} else {
			cout << "expand" << endl;
		}
	}
	return 0;
}
