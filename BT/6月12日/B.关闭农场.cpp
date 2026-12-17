#include <iostream>
#include <vector>
using namespace std;


int t;
int cnt;
int n, m;
bool vis[3010];
bool kill[3010];
vector<int> e[3010];
void dfs(int u) {
	vis[u] = true;
	for (int v : e[u]) {
		if (kill[v] || vis[v]) continue;
		dfs(v);
	}
}
bool check() {
	bool f = true;
	fill_n(&vis[1], n, 0);
	for (int i = 1; i <= n; i++) {
		if (!(vis[i] || kill[i])) {
			if (f) {
				f = false;
				dfs(i);
			} else return false;
		}
	}
	return true;
}
int main() {
	cin >> n >> m;
	for (int i = 1; i <= m; i++) {
		int u, v;
		cin >> u >> v;
		e[u].push_back(v);
		e[v].push_back(u);
	}
	cout << (check() ? "YES" : "NO") << '\n';
	for (int i = 1; i < n; i++) {
		cin >> t;
		kill[t] = true;
		cout << (check() ? "YES" : "NO") << '\n';
	}
	cin >> t;
	return 0;
}
