#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;


vector<int> p;
int vis[50010];
int n, u, v, ans;
vector<int> e[50010];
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
		p.clear();
		p.push_back(u);
		ans = res;
	} else if (res == ans) {
		p.push_back(u);
	}
	return sum;
}
int main() {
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
	sort(p.begin(), p.end());
	for (int u : p) {
		cout << u << " ";
	}
	cout << endl;
	return 0;
} 
