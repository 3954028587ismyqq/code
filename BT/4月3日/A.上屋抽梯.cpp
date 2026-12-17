#include <iostream>
#include <vector>
using namespace std;


int n;
int w[5010];
int dp[5010];
vector<pair<int, int>> e[5010];
void init(int u, int fa) {
	for (auto[v, we] : e[u]) {
		if (v == fa) continue;
		w[v] = we;
		init(v, u);
	}
}
void dfs(int u, int fa) {
	if (e[u].size() == 1) {
		dp[u] = w[u];
		return;
	}
	for (auto[v, w] : e[u]) {
		if (fa == v) continue;
		dfs(v, u);
		dp[u] += dp[v];
	}
	dp[u] = min(dp[u], w[u]);
}
int main() {
	cin >> n;
	for (int i = 1; i <= n - 1; i++) {
		int u, v, w;
		cin >> u >> v >> w;
		e[u].push_back({v, w});
		e[v].push_back({u, w});
	}
	w[1] = 0x3fffffff;
	init(1, 0);
//	for (int i = 1; i <= n; i++) {
//		cout << w[i] << " ";
//	}
//	cout << endl;
	dfs(1, 0);
//	for (int i = 1; i <= n; i++) {
//		cout << dp[i] << " ";
//	}
//	cout << endl;
	cout << dp[1] << endl;
	return 0;
}
