#include <iostream>
#include <tuple>
#include <set>
using namespace std;


int ans;
int n, m;
int fa[100010];
set<tuple<int, int, int>> e;
int find(int x) {
	if (fa[x] == 0) return x;
	else return fa[x] = find(fa[x]);
}
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		int w;
		cin >> w;
		e.insert({w, i, n + 1});
	}
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= n; j++) {
			int w;
			cin >> w;
			e.insert({w, i, j});
		}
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
