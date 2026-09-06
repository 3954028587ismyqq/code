#include <iostream>
#include <cstring>
using namespace std;


int n, m;
int a[150][150], dp[150][150];
int dfs(const int& x, const int& y) {
	if (dp[x][y] != -1) return dp[x][y];
	dp[x][y] = a[x][y];
	for (int i = max(x - m, 1); i <= n && i <= x + m; i++) {
		if (a[i][y] > a[x][y]) {
			dp[x][y] = max(dp[x][y], a[x][y] + dfs(i, y));
		}
	}
	for (int j = max(y - m, 1); j <= n && j <= y + m; j++) {
		if (a[x][j] > a[x][y]) {
			dp[x][y] = max(dp[x][y], a[x][y] + dfs(x, j));
		}
	}
	return dp[x][y];
}
int main() {
	while (cin >> n >> m) {
		if (n + m == -2) break;
		for (int i = 1; i <= n; i++) {
			for (int j = 1; j <= n; j++) {
				cin >> a[i][j];
			}
		}
		memset(dp, -1, sizeof(dp));
		cout << dfs(1, 1) << endl;
	}
	return 0;
}
