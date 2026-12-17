#include <iostream>
#include <vector>
using namespace std;


int n, ans;
int a[100010];
int dp[100010];
bool vis[100010];
vector<int> e[100010];
void dfs(int u) {
	dp[u] = 1;
	for (int v : e[u]) {
		if (!vis[v]) dfs(v);
		dp[u] += dp[v];
	}
}
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
	}
	for (int i = 1; i <= n - 1; i++) {
		int u, v;
		cin >> u >> v;
		if (a[u] < a[v]) e[v].push_back(u);
		if (a[v] < a[u]) e[u].push_back(v);
	}
	ans = 0;
	for (int i = 1; i <= n; i++) {
		if (!vis[i]) dfs(i);
		ans = max(ans, dp[i]);
	}
	cout << ans << endl;
	return 0;
}
