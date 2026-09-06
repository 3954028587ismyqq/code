#include <iostream>
#include <tuple>
#include <set>
using namespace std;


int fa[100010];
int n, c, u, v;
double w, ans, s;
set<tuple<double, int, int>> e;
int find(int x) {
	if (fa[x] == 0) return x;
	else return fa[x] = find(fa[x]);
}
int main() {
	scanf("%lf %d", &s, &n);
	while (scanf("%d %d %lf", &u, &v, &w) && u && v && w) {
		e.insert({w, u, v});
	}
	for (auto[w, u, v] : e) {
		u = find(u);
		v = find(v);
		if (u != v) {
			fa[u] = v;
			ans += w;
			c++;
		}
	}
	if (c == n - 1 && ans < s) printf("Need %.2lf miles of cable", ans);
	else printf("Impossible");
	return 0;
}
