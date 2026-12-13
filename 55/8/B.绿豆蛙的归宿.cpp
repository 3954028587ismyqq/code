#include <iostream>
#include <cstring>
#include <vector>
using namespace std;


int n, m;
double f[100010];
vector<pair<int, int>> e[100010];
double dfs(const int& u) {
	if (f[u] >= 0) return f[u];
	f[u] = 0;
	for (auto[v, w] : e[u]) {
		f[u] += (w + dfs(v));
	}
	if (f[u]) f[u] /= e[u].size();
	return f[u];
}
int main() {
	memset(f, -1, sizeof(f));
	cin >> n >> m;
	for (int i = 1; i <= m; i++) {
		int u, v, w;
		cin >> u >> v >> w;
		e[u].push_back({v, w});
	}
	printf("%.2f\n", dfs(1));
	return 0;
}
