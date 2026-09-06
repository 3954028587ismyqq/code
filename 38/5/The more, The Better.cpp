#include <iostream>
#include <cstring>
#include <vector>
using namespace std;

long long n, m, u;
long long dp[250][250], w[250];
vector<long long> g[250];
int dfs(long long u) {
	long long i = u, f = 0;
	for (long long i = 1; i <= m; i++) {
		dp[u][i] = w[u];
	}
	for (const long long& v : g[u]) {
		f += dfs(v);
		for (long long j = f + 1; j >= 1; j--) {
			for (long long k = 1; k <= j - 1; k++) {
				dp[i][j] = max(dp[i][j], dp[i][j - k] + dp[v][k]);
			}
		}
	}
	return f + 1;
}
int main() {
	while (cin >> n >> m && n && m) {
		for (long long i = 1; i <= n; i++) {
			cin >> u >> w[i];
			g[u].push_back(i);
		}
		dfs(0);
		cout << dp[0][m + 1] << endl;
	}
}
/*
7 4
6 1
0 9
2 10
7 4
4 3
2 3
2 5

0 0



1 7 4
2 6 1
3 0 9
4 2 10
5 7 4
6 4 3
7 2 3
8 2 5
*/
