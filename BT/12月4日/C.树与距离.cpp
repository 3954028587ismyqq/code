#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;


int n, ans;
int f[200010];
int id[200010];
int dep[200010];
vector<int> e[200010];
void dfs(const int& u) {
	for (const int& v : e[u]) {
		if (v == f[u]) continue;
		dep[v] = dep[u] + 1;
		f[v] = u;
		dfs(v);
	}
}
int main() {
	cin >> n;
	id[n] = n;
	for (int i = 1; i <= n - 1; i++) {
		int u, v;
		id[i] = i;
		cin >> u >> v;
		e[u].push_back(v);
		e[v].push_back(u);
	}
	dfs(1);
	sort(id + 1, id + n + 1, [&](const int& i, const int& j) {
		return dep[i] > dep[j];
	});
	for (int i = 1; i <= n; i++) {
		int u = id[i];
		if (dep[u] <= 2) continue;
		dep[f[u]] = 1;
		for (int v : e[f[u]]) {
			dep[v] = 2;
		}
		ans++;
	}
	cout << ans << endl;
	return 0;
}
