#include <bits/stdc++.h>
using namespace std;


int n, m, k;
queue<int> q;
int x, y, root;
vector<int> g[40010];
int d[40010], f[40010][30];
void bfs(int root) {
	d[root] = 1;
	q.push(root);
	while (!q.empty()) {
		int u = q.front();
		q.pop();
		for (int i = 0; i < (int)g[u].size(); i++) {
			int v = g[u][i];
			if (d[v])continue;
			d[v] = d[u] + 1;
			f[v][0] = u;
			for (int j = 1; j <= k; j++) {
				f[v][j] = f[f[v][j - 1]][j - 1];
			}
			q.push(v);
		}
	}
}
int func(int x, int y) {
	if (d[x] > d[y]) {
		swap(x, y);
	}
	for (int i = k; i >= 0; i--) {
		if (d[f[y][i]] >= d[x])y = f[y][i];
	}
	if (x == y) {
		return x;
	}
	for (int i = k; i >= 0; i--)
		if (f[x][i] != f[y][i])x = f[x][i], y = f[y][i];
	return f[x][0];
}
int main() {
	cin >> n;
	k = log2(4e4) + 1;
	for (int i = 1; i <= n; i++) {
		cin >> x >> y;
		if (y == -1) {
			root = x;
		} else {
			g[x].push_back(y);
			g[y].push_back(x);
		}
	}
	bfs(root);
	cin >> m;
	for (int i = 1; i <= m; i++) {
		cin >> x >> y;
		int c = func(x, y);
		if (c == x)cout << 1 << endl;
		else if (c == y)cout << 2 << endl;
		else cout << 0 << endl;
	}
	return 0;
}
