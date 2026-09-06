#include <iostream>
#include <tuple>
#include <set>
using namespace std;


int ans, n, m;
int fa[100010];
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
		u = find(u);
		v = find(v);
		if (u != v) {
			fa[u] = v;
			ans = max(ans, w);
		}
	}
	cout << n - 1 << " " << ans << endl;
	return 0;
}
