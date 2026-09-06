#include <iostream>
#include <cstring>
#include <deque>
using namespace std;


int n, m, x, y;
bool vis[110];
deque<int> e[110];
int w[110], dp[110][100010];
void dfs(const int& u) {
	for (int i = 0; i <= y; i++) {
		dp[u][i] = w[u];
	}
	if (y <= 0 || dp[u][y]) return;
	for (const int& v : e[u]) {
		if (vis[v]) continue;
		vis[v] = 1;
		dfs(v);
		for (int j = y; j >= 0; j--) {
			for (int k = 0; k <= j; k++) {
				dp[u][j] = max(dp[u][j], dp[u][j - k] + dp[v][k]);
			}
		}
	}
}
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		cin >> w[i];
	}
	for (int i = 1; i <= n; i++) {
		for (int j = 0; j <= 3; j++) {
			cout << dp[i][j] << " ";
		}
		cout << endl;
	}
	for (int i = 1; i <= n; i++) {
		int u, v;
		cin >> u >> v;
		e[u].push_back(v);
		e[v].push_back(u);
	}
	cin >> m;
	while (m--) {
		memset(vis, 0, sizeof(vis));
		cin >> x >> y;
		if (y <= 1) cout << w[x] << endl;
		vis[x] = 1;
		dfs(x);
		cout << dp[x][y - 1] << endl; // y - 1: 留一分钟回去
	}
	for (int i = 1; i <= n; i++) {
		for (int j = 0; j <= 3; j++) {
			cout << dp[i][j] << " ";
		}
		cout << endl;
	}
	return 0;
}
