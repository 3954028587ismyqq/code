// 欧拉 + RMQ + 树上差分
#include <iostream>
#include <vector>
#include <cmath>
using namespace std;


int tot;
int n, q;
int root;
int a[300010];
int pos[300010];
bool vis[300010];
int path[600010];
int depth[600010];
int dp[600010][20];
vector<int> e[300010];
// 欧拉路
void euler(int u, int d) {
	vis[u] = true;
	pos[u] = ++tot;
	path[tot] = u;
	depth[tot] = d;
	for (int v : e[u]) {
		if (vis[v]) continue;
		euler(v, d + 1);
		path[++tot] = u;
		depth[tot] = d;
	}
}
int lca(int x, int y) {
	int k, l, r;
	l = pos[x], r = pos[y];
	if (r < l) swap(r, l);
	k = log2(r - l + 1);
	if (depth[dp[l][k]] < depth[dp[r - (1 << k) + 1][k]]) {
		return path[dp[l][k]];
	} else {
		return path[dp[r - (1 << k) + 1][k]];
	}
}
int main() {
	cin >> n >> q >> root;
	for (int i = 1; i <= n - 1; i++) {
		int u, v;
		cin >> u >> v;
		e[u].push_back(v);
		e[v].push_back(u);
	}
	euler(root, 1);
	// RMQ
	for (int i = 1; i <= tot; i++) {
		dp[i][0] = i;
		cout << path[i] << " ";
	}
	cout << endl;
	for (int i = 1; (1 << i) <= tot; i++) {
		for (int j = 1; j + (1 << i) - 1 <= tot; j++) {
			if (depth[dp[j][i - 1]] <= depth[dp[j + (1 << (i - 1))][i - 1]]) {
				dp[j][i] = dp[j][i - 1];
			} else {
				dp[j][i] = dp[j + (1 << (i - 1))][i - 1];
			}
		}
	}
	while (q--) {
		int u, v;
		cin >> u >> v;
		cout << lca(u, v) << endl;
	}
	return 0;
}
