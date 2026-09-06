#include <iostream>
#include <vector>
using namespace std;


int n, m;
int u, v;
bool vis[110];
vector<int> g[110];
void dfs(int u) {
	for (int v : g[u]) {
		if (vis[v]) {
			cout << "NO" << endl;
			exit(0);
		}
		vis[v] = 1;
		dfs(v);
	}
}
int main() {
	cin >> n >> m;
	for (int i = 1; i <= m; i++) {
		cin >> u >> v;
		g[u].push_back(v);
	}
	vis[u] = 1;
	dfs(u);
	cout << "YES" << endl;
	return 0;
}
