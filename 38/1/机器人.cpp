#include <iostream>
#include <cstring>
using namespace std;


int mod = 10000;
int n, m;
int dp[105][105], a[105][105];
int cal(int x, int y, int z, int e) {
	return abs(x - z) + abs(y - e);
}
int dfs(int x, int y) {
	if (dp[x][y] != -1) {
		return dp[x][y];
	}
	dp[x][y] = 0;
	for (int i = x; i <= n; i++) {
		for (int j = y; j <= m; j++) {
			if (i == x && j == y) continue;
			if (cal(x, y, i, j) > a[x][y]) break;
			dp[x][y] = (dp[x][y] + dfs(i, j)) % mod;
		}
	}
	return dp[x][y];
}
int main() {
	int t;
	cin >> t;
	while (t--) {
		memset(dp, -1, sizeof(dp));
		cin >> n >> m;
		for (int i = 1; i <= n; i++) {
			for (int j = 1; j <= m; j++) {
				cin >> a[i][j];
			}
		}
		dp[n][m] = 1;
		cout << dfs(1, 1) << endl;
	}
	return 0;
}
