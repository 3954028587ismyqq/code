#include <iostream>
#include <vector>
#include <stack>
using namespace std;


int ans;
int times;
int n, m, c;
stack<int> s;
int in[5010];
int dfn[5010];
int low[5010];
int cnt[5010];
int scc[5010];
vector<int> e[5010];
void dfs(int u, int fa) {
	s.push(u);
	dfn[u] = low[u] = ++times;
	for (int v : e[u]) {
		if (!dfn[v]) {
			dfs(v, u);
			low[u] = min(low[u], low[v]);
			if (dfn[u] < low[v]) {
				cnt[u]++;
				cnt[v]++;
			}
		} else if (v != fa) {
			low[u] = min(low[u], dfn[v]);
		}
	}
	if (dfn[u] == low[u]) {
		c++;
		int x;
		while (x != u) {
			x = s.top();
			s.pop();
			scc[x] = c;
		}
	}
}
int main() {
	cin >> n >> m;
	for (int i = 1; i <= m; i++) {
		int u, v;
		cin >> u >> v;
		e[u].push_back(v);
		e[v].push_back(u);
	}
	dfs(1, 0);
	for (int i = 1; i <= n; i++) {
		in[scc[i]] += cnt[i];
	}
	for (int i = 1; i <= c; i++) {
		if (in[i] == 1) {
			ans++;
		}
	}
	cout << (ans + 1) / 2 << endl;
	return 0;
}
