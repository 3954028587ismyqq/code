#include <iostream>
#include <vector>
using namespace std;


int n;
int node, far;
vector<int> e[50010];
void dfs(int u, int fa, int step, int& node, int& far) {
	if (far < step) {
		far = step;
		node = u;
	}
	for (int v : e[u]) {
		if (v == fa) continue;
		dfs(v, u, step + 1, node, far);
	}
}
int main() {
	cin >> n;
	for (int i = 1; i <= n - 1; i++) {
		int u, v;
		cin >> u >> v;
		e[u].push_back(v);
		e[v].push_back(u);
	}
	dfs(1, 0, 0, node, far);
	dfs(node, 0, 0, node, far);
	cout << far << endl;
	return 0;
}
