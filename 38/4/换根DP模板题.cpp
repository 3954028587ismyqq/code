#include <iostream>
#include <vector>
using namespace std;


long long n, x, y, ans, poi;
long long d[1000010], f[1000010];
long long sizee[1000010];
vector<long long> g[1000010];
void dfs(long long u) {
	sizee[u] = 1;
	for (long long i = 0; i < g[u].size(); i++) {
		long long v = g[u][i];
		if (d[v]) continue;
		d[v] = d[u] + 1;
		f[1] += d[v];
		dfs(v);
		sizee[u] += sizee[v];
	}
}
void dfs(long long u, long long fa) {
	for (long long i = 0; i < g[u].size(); i++) {
		long long v = g[u][i];
		if (v == fa) continue;
		f[v] = f[u] + n - 2 * sizee[v];
		dfs(v, u);
	}
	if (f[u] > ans) {
		ans = f[u];
		poi = u;
	}
	if (f[u] == ans) {
		poi = min(u, poi);
	}
}
int main() {
	cin >> n;
	for (long long i = 1; i < n; i++) {
		cin >> x >> y;
		g[x].push_back(y);
		g[y].push_back(x);
	}
	d[1] = f[1] = 1;
	dfs(1);
	dfs(1, 0);
	cout << poi << endl;
	return 0;
}
