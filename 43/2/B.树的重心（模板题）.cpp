#include <iostream>
#include <vector>
using namespace std;


int n, u, v;
int s[100010];
int vis[100010];
int ans = 0x3fffffff;
vector<int> e[100010];
int dfs(int u) {
	vis[u] = true;
	int res = 0;
	int sum = 1, r;
	for (int v : e[u]) {
		if (!vis[v]) {
			r = dfs(v);
			res = max(res, r);
			sum += r;
		}
	}
	res = max(res, n - sum);
	ans = min(ans, res);
	return sum;
}
int main() {
	cin >> n;
	for (int i = 1; i <= n - 1; i++) {
		cin >> u >> v;
		e[u].push_back(v);
		e[v].push_back(u);
	}
	dfs(1);
	cout << ans << endl;
	return 0;
}
