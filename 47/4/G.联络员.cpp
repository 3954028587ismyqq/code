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
		int p, u, v, w;
		cin >> p >> u >> v >> w;
		if (p == 1) {
			u = find(u);
			v = find(v);
			if (u != v) {
				fa[u] = v;
			}
			ans += w;
		} else e.insert({w, u, v});
	}
	for (auto[w, u, v] : e) {
		u = find(u);
		v = find(v);
		if (u != v) {
			fa[u] = v;
			ans += w;
		}
	}
	cout << ans << endl;
	return 0;
}
