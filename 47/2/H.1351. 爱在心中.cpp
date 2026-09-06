#include <iostream>
#include <vector>
#include <stack>
using namespace std;


int times;
int n, m, c;
int sum, ans;
stack<int> s;
int in[2000010];
int dfn[2000010];
int low[2000010];
int scc[2000010];
int cnt[2000010];
vector<int> e[2000010];
vector<int> e2[2000010];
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
			if (cnt[c] == 2) sum++;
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
				in[scc[v]]++;
			}
		}
	}
	cout << sum << endl;
	for (int i = 1; i <= c; i++) {
		if (!ans && in[i] == c - 1 && cnt[i] > 1) {
			ans = i;
			break;
		}
	}
	for (int i = 1; i <= n; i++) if (scc[i] == ans) cout << i << " ";
	return 0;
}
