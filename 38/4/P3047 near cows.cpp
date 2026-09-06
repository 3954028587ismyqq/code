#include <iostream>
#include <vector>
using namespace std;


int n, k, x, y;
int dp[2][200007][27];
int val[200007];
vector<int> g[200007];
void init(int u, int fa) {
	for (int i = 0; i <= k; i++) {
		dp[0][u][i] = val[u];
	}
	for (int i = 0; i < (int)g[u].size(); i++) {
		int v = g[u][i];
		if (v == fa) continue;
		init(v, u);
		for (int j = 1; j <= k; j++) {
			dp[0][u][j] += dp[0][v][j - 1];
		}
	}
}
void dfs(int u, int fa) {
	for (int i = 0; i < (int)g[u].size(); i++) {
		int v = g[u][i];
		if (v == fa) continue;
		dp[1][v][1] = dp[0][v][1] + dp[1][u][0];
		for (int j = 2; j <= k; j++) {
			dp[1][v][j] = dp[0][v][j] + dp[1][u][j - 1] - dp[0][v][j - 2];
		}
		dfs(v, u);
	}
}
int main() {
	scanf("%d%d", &n, &k);
	for (int i = 1; i < n; i++) {
		scanf("%d%d", &x, &y);
		g[x].emplace_back(y);
		g[y].emplace_back(x);
	}
	for (int i = 1; i <= n; i++) {
		scanf("%d", val + i);
	}
	init(1, -1);
	for (int i = 1; i <= n; i++) {
		for (int j = 0; j <= k; j++) {
			dp[1][i][j] = dp[0][i][j];
		}
	}
	dfs(1, -1);
	for (int i = 1; i <= n; i++) {
		printf("%d\n", dp[1][i][k]);
	}
	return 0;
}
