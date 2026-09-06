#include <iostream>
#include <deque>
using namespace std;


int n, ans = 0, dep = 0;
int dp[100010];
int col[100010];
deque<int> e[100010];
int dfs(int u) {
	if (dp[u]) return dp[u];
	cout << string(dep, '\t') << u << endl;
	dp[u] = 1;
	dep++;
	for (const int& v : e[u]) {
		if (col[v] != col[u]) {
			dp[u] = max(dp[u], dfs(v) + 1);
		}
	}
	dep--;
	return dp[u];
}
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) cin >> col[i];
	for (int u, v, i = 1; i < n; i++) cin >> u >> v, e[u].push_back(v), e[v].push_back(u);
	cout << dfs(4) << endl;
	return 0;


	for (int i = 1; i <= n; i++) ans = max(dfs(i), ans);
	for (int i = 1; i <= n; i++) cout << dp[i] << "\t";
	cout << endl;
	cout << ans << endl;
	return 0;
}
