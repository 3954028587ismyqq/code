#include <iostream>
#include <tuple>
#include <cmath>
#include <set>
using namespace std;


double ans;
int x[1010];
int y[1010];
int n, m, c;
int fa[1010];
set<tuple<double, int, int>> e;
int find(int x) {
	//	cout << x << endl;
	if (fa[x] == x) return x;
	else return fa[x] = find(fa[x]);
}
int main() {
	cin >> n >> m;
	for (int i = 1; i <= n; i++) {
		fa[i] = i;
		cin >> x[i] >> y[i];
		for (int j = 1; j < i; j++) {
			double dx, dy, dl;
			dx = x[i] - x[j];
			dy = y[i] - y[j];
			dl = sqrt(dx * dx + dy * dy);
			e.insert({dl, i, j});
		}
	}
	for (int i = 1; i <= m; i++) {
		int u, v;
		cin >> u >> v;
		u = find(u);
		v = find(v);
		if (u != v) {
			fa[u] = v;
		}
	}
	for (auto[w, u, v] : e) {
		u = find(u);
		v = find(v);
		if (u != v) {
			ans += w;
			fa[u] = v;
		}
	}
	printf("%.2f", ans);
	return 0;
}
