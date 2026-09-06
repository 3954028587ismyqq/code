#include <iostream>
#include <tuple>
#include <set>
using namespace std;


int ans;
int n, m, c;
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
		c += w;
	}
	for (auto[w, u, v] : e) {
		u = find(u);
		v = find(v);
		if (u != v) {
			fa[u] = v;
			ans += w;
		}
	}
	cout << c - ans << endl;
	return 0;
}
