#include <iostream>
#include <deque>
using namespace std;

const long long mod = 1e9 + 7;


long long n, k;
deque<long long> g[100010];
long long color[100010];
long long dp[100010][4];
void dfs(long long u, long long fa) {
	dp[u][1] = dp[u][2] = dp[u][3] = 1;
	for (const long long& v : g[u]) {
		if (v == fa) continue;
		dfs(v, u);
		dp[u][1] = dp[u][1] * ((dp[v][2] + dp[v][3]) % mod) % mod;
		dp[u][2] = dp[u][2] * ((dp[v][1] + dp[v][3]) % mod) % mod;
		dp[u][3] = dp[u][3] * ((dp[v][1] + dp[v][2]) % mod) % mod;
	}
	if (color[u] == 1) {
		dp[u][2] = dp[u][3] = 0;
	} else if (color[u] == 2) {
		dp[u][1] = dp[u][3] = 0;
	} else if (color[u] == 3) {
		dp[u][1] = dp[u][2] = 0;
	}
}
int main() {
	cin >> n >> k;
	for (long long i = 1; i <= n - 1; i++) {
		long long u, v;
		cin >> u >> v;
		g[u].push_back(v);
		g[v].push_back(u);
	}
	for (long long i = 1; i <= k; i++) {
		long long u, c;
		cin >> u >> c;
		color[u] = c;
	}
	dfs(1, -1);
	cout << (dp[1][1] + dp[1][2] + dp[1][3]) % mod << endl;
	return 0;
}
