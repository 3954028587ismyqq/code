#include <unordered_map>
#include <iostream>
#include <cstring>
#include <vector>
using namespace std;
#define printf(...) ;


int t, q;
int n, root;
int f[10010];
int f2[10010];
int di[10010];
bool vis[10010];
vector<int> ask[10010];
vector<pair<int, int>> asks;
vector<pair<int, int>> e[10010];
unordered_map<int, unordered_map<int, int>> mp;
void init(int n) {
	mp.clear();
	asks.clear();
	memset(f, 0, sizeof(f));
	memset(f2, 0, sizeof(f2));
	memset(di, 0, sizeof(di));
	memset(vis, 0, sizeof(vis));
	for (int i = 1; i <= n; i++) {
		ask[i].clear();
	}
}
int find(int x) {
	if (f[x] == x) return x;
	else return f[x] = find(f[x]);
}
int dis(int u, int v) {
	int ans = 0;
	while (u != v) {
		ans += di[u];
		u = f2[u];
	}
	return ans;
}
void dfs(int u, int fa) {
	for (auto[v, d] : e[u]) {
		if (v == fa) continue;
		printf("u:%d fa:%d  start v:%d\n", u, fa, v);
		di[v] = d;
		f2[v] = u;
		dfs(v, u);
	}
	vis[u] = true;
	for (int v : ask[u]) {
		if (vis[v]) {
			int mid = find(v);
			printf("\t\tu:%d  v:%d\n", u, v);
			mp[u][v] = mp[v][u] = dis(u, mid) + dis(v, mid);
			printf("\t\t\tu:%d ==%d==> mid:%d ==%d=> v:%d\n", u, dis(u, mid), mid, dis(v, mid), v);
		}
	}
	f[u] = fa;
}
int main() {
	cin >> t;
	while (t--) {
		cin >> n >> q;
		for (int i = 1; i <= n - 1; i++) {
			int u, v, d;
			cin >> u >> v >> d;
			f[u] = u, f[v] = v;
			root ^= v ^ i;
			e[u].emplace_back(v, d);
			e[v].emplace_back(u, d);
		}
		root ^= n;
		printf("\033[31mroot: %d\033[0m\n", root);
		for (int i = 1; i <= q; i++) {
			int x, y;
			cin >> x >> y;
			asks.emplace_back(x, y);
			if (x == y) {
				mp[y][x] = mp[x][y] = 0;
				continue;
			}
			ask[x].push_back(y);
			ask[y].push_back(x);
		}
		printf("\033[32m");
		dfs(root, 0);
		printf("\n\033[0m");
		for (auto[x, y] : asks) {
			cout << mp[x][y] << "\n";
		}
		init(n);
	}
	return 0;
}
