// POJ 2728 "Desert King"
#include <algorithm>
#include <iostream>
#include <cstring>
#include <vector>
#include <tuple>
#include <cmath>
using namespace std;

const double EPS = 1e-6;
const double INF = 0x3fffffff;


int x[1010];
int y[1010];
int z[1010];
int fa[1010];
int n, k, dx, dy, dz;
double l, r, mid, len;
struct edge {
	int u, v;
	double l, w;
	edge(int u, int v, double l, double w): u(u), v(v), l(l), w(w) {}
	bool operator<(const edge& o) const {
		return w - mid * l < o.w - mid * o.l;
	}
};
vector<edge> e;
inline int find(int x) {
	if (!fa[x]) return x;
	return fa[x] = find(fa[x]);
}
bool check() {
	memset(fa, 0, sizeof(fa));
	// from small to huge
	sort(e.begin(), e.end());
	double sum = 0;
	for (const edge& t : e) {
		int u, v;
		double l, w;
		u = t.u, v = t.v;
		l = t.l, w = t.w;
		u = find(u), v = find(v);
		if (u != v) {
			fa[u] = v;
			sum += w - mid * l;
		}
	}
	return sum >= 0;
}
int main() {
//	freopen("input.txt", "r", stdin);
	while (cin >> n && n) {
		l = r = 0;
		e.clear();
		for (int i = 1; i <= n; i++) {
			cin >> x[i] >> y[i] >> z[i];
			for (int j = 1; j < i; j++) {
				dx = abs(x[i] - x[j]);
				dy = abs(y[i] - y[j]);
				dz = abs(z[i] - z[j]);
				len = sqrt(dx * dx + dy * dy);
				e.emplace_back(i, j, len, dz);
				if (len) r = max(r, dz / len);
			}
		}
		printf("\033[32m%.6f\t%.6f\033[0m\n", l, r);
		while (l + EPS < r) {
			mid = (l + r) / 2;
			if (check()) {
				l = mid;
			} else {
				r = mid;
			}
			printf("\033[32m%.6f\t%.6f\033[0m\n", l, r);
		}
		printf("\033[31m");
		printf("%.3f\n", r);
		printf("\033[0m");
	}
	return 0;
}
