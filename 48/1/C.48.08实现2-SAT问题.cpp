#include <iostream>
#include <vector>
using namespace std;


int n, m;
/*
  0 1 2
N 0 2 4
Y 1 3 5
*/
int vis[210];
vector<int> e[210];
bool dfs(int u) {
	if (vis[u ^ 1]) return false;
	if (vis[u]) return true;
	vis[u] = true;
	for (int v : e[u]) {
		if (vis[v]) continue;
		if (!dfs(v)) return false;
	}
	return true;
}
int main() {
	cin >> n >> m;
	for (int i = 1; i <= m; i++) {
		int op, u, v;
		cin >> op >> u >> v;
		u <<= 1, v <<= 1;
		if (op == 0) {
			e[u].push_back(u ^ 1);
			e[v].push_back(v ^ 1);
		} else {
			e[u].push_back(v ^ 1);
			e[v].push_back(u ^ 1);
		} 
	}
	for (int i = 0; i < n - i; i += 2) {
		if (!(vis[i] || vis[i ^ 1])) {
			if (!dfs(i)) {
				fill_n(&vis[i], n - i, false);
				if (!dfs(i ^ 1)) {
					cout << "NO\n";
					return 0;
				}
			}
		}
	}
	cout << "YES\n";
	return 0;
}
