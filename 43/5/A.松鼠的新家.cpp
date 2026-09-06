#include <iostream>
#include <vector>
#include <cmath>
using namespace std;


int n;
int a[300010];
int w[300010];
int dep[300010];
int dp[300010][20];
vector<int> e[300010];
void dfs(int u, int fa) {
	dp[u][0] = fa;
	dep[u] = dep[fa] + 1;
	for (int v : e[u]) {
		if (v == fa) continue;
		dfs(v, u);
	}
}
int lca(int x, int y) {
	if (dep[x] < dep[y]) swap(x, y);
	int k = log2(dep[x]) + 1;
	while(k--) {
		if (dep[dp[x][k]] >= dep[y]) {
			x = dp[x][k];
		}
	}
	k = log2(dep[x]) + 1;
	while (k--) {
		if (dp[x][k] != dp[y][k]) {
			x = dp[x][k];
			y = dp[y][k];
		}
	}
	return dp[x][0];
}
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
	}
	for (int i = 1; i <= n - 1; i++) {
		int u, v;
		cin >> u >> v;
		e[u].push_back(v);
		e[v].push_back(u);
	}
	dfs(1, 0);
	for (int i = 1; i <= n; i++) {
		cout << dep[i] << " ";
	}
	cout << endl;
	for (int i = 1; (i << 1) <= n; i++) {
		for (int j = 1; (j + i) <= n; j++) {
			dp[j][i] = dp[dp[j][i - 1]][i - 1];
		}
	}
	for (int i = 0; (i << 1) <= n; i++) {
		for (int j = 1; (j + i) <= n; j++) {
			cout << dp[i][j] << " ";
		}
		cout << endl;
	}
	cout << endl;
	for (int i = 1; i <= n - 1; i++) {
		int k = lca(a[i], a[i + 1]);
		// a[i] ==> lca - 1;
		w[a[i]]++;
		w[k]--;
		// a[i + 1] + 1 ==> lca;
		w[dp[a[i + 1]][0]]++;
		w[dp[k][0]]--;
	}
	for (int i = 1; i <= n; i++) {
		cout << w[i] << " ";
	}
	cout << endl;
	for (int i = 1; i <= n; i++) {
		if (e[i].size() == 1) {
			int t = i;
			int last = 0;
			while (t != 0) {
				w[t] += last;
				last = w[t];
				t = dp[t][0];
			}
		}
	}
	for (int i = 1; i <= n; i++) {
		cout << w[i] << endl;
	}
	return 0;
}
