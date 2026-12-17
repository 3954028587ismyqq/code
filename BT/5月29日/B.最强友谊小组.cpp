#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;


int n, m, ans;
int id[200010];
int fa[200010];
int cnt[200010];
bool vis[200010];
vector<int> e[200010];
int main() {
	cin >> n >> m;
	for (int i = 1; i <= m; i++) {
		int u, v;
		cin >> u >> v;
		e[u].push_back(v);
		e[v].push_back(u);
		id[i] = i, fa[i] = i;
	}
	sort(id + 1, id + n + 1, [](int i, int j) {
		return e[i].size() > e[j].size();
	});
	for (int i = 1; i <= n; i++) {
		int u = id[i];
		for (int v : e[u]) {
			if (!vis[v]) continue;
			
		}
		ans = max(ans, (int)e[u].size());
	}
	return 0;
}
