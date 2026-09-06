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
			sum = max(sum, cnt[c]);
		}
	}
}
int main() {
	cin >> n >> m;
	for (int i = 1; i <= m; i++) {
		int u, v, t;
		cin >> u >> v >> t;
		e[u].push_back(v);
		if (t == 2) e[v].push_back(u);
	}
	dfs(1);
	cout << sum << endl;
	for (int i = 1; i <= n; i++) {
		if (!ans && cnt[scc[i]] == sum) {
			ans = scc[i];
		}
		if (scc[i] == ans) {
			cout << i << " ";
		}
	}
	return 0;
}
