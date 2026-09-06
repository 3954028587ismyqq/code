#include <iostream>
#include <vector>
#include <stack>
using namespace std;


int times;
int n, m, c;
int sum, ans;
stack<int> s;
int dfn[10010];
int low[10010];
int scc[10010];
int cnt[10010];
vector<int> e[10010];
vector<int> e2[10010];
void dfs(int u) {
	dfn[u] = low[u] = ++times;
	s.push(u);
	for (int v : e[u]) {
		if (dfn[v] == 0) {
			dfs(v);
			low[u] = min(low[u], low[v]);
		} else {
			if (scc[v] == 0) {
				low[u] = min(low[u], dfn[v]);
			}
		}
	}
	if (dfn[u] == low[u]) {
		int v;
		c++;
		while (v != u) {
			v = s.top();
			scc[v] = c;
			cnt[c]++;
			s.pop();
		}
	}
}
int main() {
	cin >> n >> m;
	for (int i = 1; i <= m; i++) {
		int u, v;
		cin >> u >> v;
		e[u].push_back(v);
	}
	dfs(1);
	for (int u = 1; u <= n; u++) {
		for (int v : e[u]) {
			if (scc[u] != scc[v]) {
				e2[scc[u]].push_back(scc[v]);
			}
		}
	}
//	cout << c << endl;
	sum = ans = 0;
	for (int i = 1; i <= c; i++) {
		if (e2[i].size() == 0) {
			sum++;
			ans = cnt[i];
		}
	}
	if (sum == 1) cout << ans << endl;
	else cout << 0 << endl;
	return 0;
}
/*
5 10
2 5
5 2
1 3
3 1
4 1
2 3
4 2
1 2
2 4
5 3
*/
