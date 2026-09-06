#include <iostream>
#include <cstring>
#include <vector>
#include <stack>
#include <set>
using namespace std;


int n, m;
int dfn[110];
int low[110];
stack<int> s;
int times = 0;
int sccno[110];
int scc_cnt = 0;
set<int> scc[110];
vector<int> e[110];
void dfs(int u) {
	dfn[u] = low[u] = ++times;
	s.push(u);
	for (int v : e[u]) {
		if (dfn[v] == 0) {
			dfs(v);
			low[u] = min(low[u], low[v]);
		} else if (!sccno[v]) {
			low[u] = min(low[u], dfn[v]);
		}
	}
	if (low[u] == dfn[u]) {
		scc_cnt++;
		while (!s.empty()) {
			int x = s.top();
			s.pop();
			sccno[x] = scc_cnt;
			scc[scc_cnt].insert(x);
			if (x == u) break;
		}
	}
}
int main() {
	cin >> n >> m;
	for (int i = 1; i <= m; ++i) {
		int u, v;
		cin >> u >> v;
		e[u].push_back(v);
	}
	for (int i = 1; i <= n; i++) {
		if (!dfn[i]) {
			dfs(i);
		}
	}
	cout << scc_cnt << endl;
	for (int i = 1; i <= scc_cnt; i++) {
		for (int it : scc[i]) {
			cout << it << " ";
		}
		cout << endl;
	}
	return 0;
}
