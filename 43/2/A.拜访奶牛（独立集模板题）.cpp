#include <iostream>
#include <vector>
using namespace std;


int n;
int dp[50010][2];
vector<int> e[50010];
void dfs(int u, int fa) {
	dp[u][0] = dp[u][1] = 1;
	for (int v : e[u]) {
		if (v == fa) continue;
		dfs(v, u);
		dp[u][0] = (dp[u][0] * (dp[v][0] + dp[v][1])) % 10081;
		dp[u][1] = (dp[u][1] * dp[v][0]) % 10081;
	}
}
int main() {
	cin >> n;
	for (int i = 1, u, v; i <= n - 1; i++) {
		cin >> u >> v;
		e[u].push_back(v);
		e[v].push_back(u);
	}
	dfs(1, 0);
	cout << (dp[1][0] + dp[1][1]) % 10081;
	return 0;
}
