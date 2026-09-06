#include <iostream>
#include <tuple>
#include <cmath>
#include <set>
using namespace std;


double ans;
int x[510];
int y[510];
int n, m, c;
int fa[510];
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
	c = n;
	for (auto[w, u, v] : e) {
		if (c <= m) break;
		u = find(u);
		v = find(v);
		if (u != v) {
			c--;
			ans = w;
			fa[u] = v;
		}
	}
	printf("%.2f", ans);
	return 0;
}
/*
10 3
7 10
2 2
3 10
2 6
9 4
1 5
4 9
8 0
0 6
3 7
*/
