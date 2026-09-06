#include <iostream>
#include <tuple>
#include <set>
using namespace std;


int n, m;
int fa[510];
int ans, ans2;
int maxn[510];
set<tuple<int, int, int>> e;
int find(int x) {
	if (fa[x] == 0) return x;
	else return fa[x] = find(fa[x]);
}
int main() {
	cin >> n >> m;
	for (int i = 1; i <= m; i++) {
		int u, v, w;
		cin >> u >> v >> w;
		e.insert({w, u, v});
	}
	for (auto[w, u, v] : e) {
		int x, y;
		x = find(u);
		y = find(v);
		if (x != y) {
			fa[x] = y;
			ans += w;
			maxn[u] = max(maxn[u], w);
			maxn[v] = max(maxn[v], w);
		}
	}
	ans2 = 0x3fffffff;
	for (auto[w, u, v] : e) {
		ans2 = min(ans2, ans - maxn[u] + w);
		ans2 = min(ans2, ans - maxn[v] + w);
	}
	cout << ans2 << endl;
	return 0;
}
