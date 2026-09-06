#include <iostream>
#include <cstring>
#include <vector>
using namespace std;


int n, m;
vector<pair<int, int>> e[40010];
void dfs(int u, int fa, int step, int& id, int& ans) {
	if (step > ans) {
		id = u;
		ans = step;
	}
	for (auto[v, w] : e[u]) {
		if (v == fa) continue;
		dfs(v, u, step + w, id, ans);
	}
}
int main() {
	cin >> n >> m;
	for (int i = 1; i <= m; i++) {
		char t;
		int u, v, w;
		cin >> u >> v >> w >> t;
		e[u].emplace_back(v, w);
		e[v].emplace_back(u, w);
	}
	int node, far;
	dfs(1, 0, 0, node, far);
	dfs(node, 0, 0, node, far);
	cout << far << endl;
	return 0;
}
