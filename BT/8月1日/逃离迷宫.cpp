#include <iostream>
#include <cstring>
#include <vector>
using namespace std;


int n, m;
int ans = 0;
bool dp[200010]; 
vector<int> g[200010];
int a[200010], f[200010], deep[200010];

inline void dfs(const int& u, const int& fa) {
	deep[u] = deep[fa] + 1;
	if (f[u]) { 
		a[u] = deep[u];
		return;
	}

	if (g[u].size() == 1 && u != 1) { 
		dp[u] = 1;
		return;
	}
	bool flag = 0;
	for (const int& j : g[u]) { 
		if (j == fa) continue; 
		dfs(j, u); 
		a[u] = min(a[u], a[j]); 
		if (dp[j]) flag = 1; 
	}
	if (flag && deep[u] - 1 < a[u] - deep[u]) dp[u] = 1; 
}

inline void dfs2(const int& u, const int& fa) {
	if (deep[u] - 1 >= a[u] - deep[u]) {
		ans ++;
		return; 
	}
	for (const int& j : g[u]) {
		if (j == fa) continue;
		dfs2(j, u);
	}
}

int main() {
	int t;
	cin >> t;
	while (t -- ) {
		scanf("%d%d", &n, &m);
		ans = 0;
		memset(a, 0x3f3f3f3f, sizeof a);
		memset(dp, 0, sizeof dp);
		memset(f, 0, sizeof f);
		memset(deep, 0, sizeof deep);
		for (int i = 0; i <= n; i ++ ) {
			vector<int> t;
			g[i].swap(t);
		}
		for (int i = 1; i <= m; i ++ ) {
			int x;
			scanf("%d", &x);
			f[x] = 1;
		}
		for (int i = 1; i <= n - 1; i ++ ) {
			int u, v;
			scanf("%d%d", &u, &v);
			g[u].push_back(v);
			g[v].push_back(u);
		}
		dfs(1, 0);
		if (dp[1]) printf("-1\n");
		else {
			dfs2(1, 0);
			printf("%d\n", ans);
		}
	}
	return 0;
}

