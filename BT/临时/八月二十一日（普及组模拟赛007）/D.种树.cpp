#include <iostream>
#include <deque>
using namespace std;


deque<int> e[200010];
int n, w[200010], dep[200010];
long long sum[200010], ans, tmp;
void dfs(int u, int fa) {
	sum[u] = w[u];
	for (int v : e[u]) {
		if (v == fa) continue;
		dep[v] = dep[u] + 1;
		dfs(v, u);
		sum[u] += sum[v];
	}
	tmp += (long long)w[u] * dep[u];
}
void dfs(int u, int fa, long long dis) {
	ans = min(ans, dis);
	for (int v : e[u]) {
		if (v == fa) continue;
		dfs(v, u, dis + sum[1] - (long long)(sum[v] << 1));
	}
}
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		cin >> w[i];
	}
	for (int i = 1; i < n; i++) {
		int u, v;
		cin >> u >> v;
		e[u].push_back(v);
		e[v].push_back(u);
	}
	dep[1] = 0;
	tmp = 0;
	dfs(1, 0);
	ans = INT64_MAX;
	dfs(1, 0, tmp);
	cout << ans << endl;
	return 0;
}
