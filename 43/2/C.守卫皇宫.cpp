#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;


int n;
int w[10010];
int dp[10010][3];
vector<int> e[10010];
void dfs(int u, int fa) {
	dp[u][0] = 1e9;  // 被孩子覆盖
	dp[u][1] = w[u]; // 被自己覆盖
	dp[u][2] = 0;    // 被父亲覆盖
	int s = 0;
	bool f = 0;
	int ans = 1e9;
	for (int v : e[u]) {
		if (v == fa) continue;
		dfs(v, u);
		dp[u][1] += min({dp[v][0], dp[v][1], dp[v][2]});
		s += min(dp[v][0], dp[v][1]);
		if (dp[v][1] <= dp[v][0]) f = 1;
		ans = min(ans, dp[v][1] - dp[v][0]);
		dp[u][0] = s;
	}
	if (!f && ans != 1e9) {
		dp[u][0] += ans;
	}
	dp[u][2] = s;
}
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		int t, len;
		cin >> t >> w[i] >> len;
		e[i].resize(len);
		for (auto& it : e[i]) {
			cin >> it;
		}
	}
	dfs(1, 0);
	cout << min(dp[1][0], dp[1][1]);
	return 0;
}
