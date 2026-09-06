#include <iostream>
#include <vector>
using namespace std;


int vis[20010];
vector<int> e[20010];
int t, n, u, v, ans, p;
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
	if (res < ans) {
		p = u;
		ans = res;
	} else if (res == ans) {
		p = min(p, u);
	}
	return sum;
}
int main() {
	cin >> t;
	while (t--) {
		p = 0x3fffffff;
		ans = 0x3fffffff;
		for (int i = 1; i <= n; i++) {
			e[i].clear();
			vis[i] = 0;
		}
		cin >> n;
		for (int i = 1; i <= n - 1; i++) {
			cin >> u >> v;
			e[u].push_back(v);
			e[v].push_back(u);
		}
		dfs(1);
		cout << p << " " << ans << endl;
	}
	return 0;
}
