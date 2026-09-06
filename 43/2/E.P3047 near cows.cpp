#include<algorithm>
#include<iostream>
#include<vector>
using namespace std;


const int maxn = 100005;
int ans[maxn], head[maxn], father[maxn];
int dp[maxn][22][2];
int n, m, cnt;
struct edge {
	int to, next;
} f[maxn * 2];
inline void add(int u, int v) {
	f[++cnt].to = v;
	f[cnt].next = head[u];
	head[u] = cnt;
}
inline void dfs(int u, int fa) {
	int sum = 0;
	father[u] = fa;
	for (int k = 1; k <= m; k++) dp[u][k][0] = dp[u][0][0];
	for (int i = head[u]; i; i = f[i].next) {
		int v = f[i].to;
		if (v == fa) continue;
		dfs(v, u);
		for (int k = 1; k <= m; k++) dp[u][k][0] += dp[v][k - 1][0];
	}
	for (int i = head[u]; i; i = f[i].next) {
		int v = f[i].to;
		if (v == fa) continue;
		dp[v][1][1] = dp[u][0][0];
		for (int k = 2; k <= m; k++) dp[v][k][1] = dp[u][k - 1][0] - dp[v][k - 2][0];
	}
}
int main() {
	int u, v;
	cin >> n >> m;
	for (int i = 1; i <= n - 1; i++) {
		cin >> u >> v;
		add(u, v), add(v, u);
	}
	for (int i = 1; i <= n; i++) cin >> dp[i][0][0];
	dfs(1, 0);
	for (int i = 1; i <= n; i++) { //枚举试点
		ans[i] = dp[i][m][0];
		int u = i;
		for (int j = 1; j <= m; j++) {
			ans[i] += dp[u][m - j + 1][1];
			u = father[u];
			if (!u) break;
		}
	}
	for (int i = 1; i <= n; i++) cout << ans[i] << endl;
	return 0;
}

