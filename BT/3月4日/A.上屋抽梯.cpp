#include <iostream>
#include <vector>
using namespace std;


int n;
int w[5010];
int dp[5010];
vector<int> e[5010];
void dfs(int u, int fa) {
	if (e[u].empty()) {
		dp[u] = w[u];
		return;
	}
	for (int v : e[u]) {
		if (fa == v) continue;
		dfs(v, u);
		dp[u] += dp[v];
	}
	dp[u] = min(dp[u], w[u]);
}
int main() {
	cin >> n;
	for (int i = 1; i <= n - 1; i++) {
		int u, v;
		cin >> u >> v >> w[i];
		e[u].push_back(v);
		e[v].push_back(u);
	}
	dfs(1, 0);
	cout << dp[1] << endl;
	return 0;
}
