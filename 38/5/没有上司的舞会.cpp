#include <iostream>
#include <deque>
using namespace std;
int n, l, k;
int w[6010];
deque<int> g[6010];
int dp[6010][2];
void dfs(int u, int fa) {
	dp[u][0] = 0;
	dp[u][1] = w[u];
	for (const int& v : g[u]) {
		if (v == fa) continue;
		dfs(v, u);
		dp[u][0] += max(dp[v][0], dp[v][1]);
		dp[u][1] += dp[v][0];
	}
}
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		cin >> w[i];
	}
	for (int i = 1; i <= n - 1; i++) {
		cin >> l >> k;
		g[k].push_back(l);
		g[l].push_back(k);
	}
	dfs(1, 0);
	cout << max(dp[1][0], dp[1][1]) << endl;
	return 0;
}
