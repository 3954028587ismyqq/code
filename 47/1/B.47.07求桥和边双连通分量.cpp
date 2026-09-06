#include <iostream>
#include <cstring>
#include <vector>
#include <stack>
using namespace std;


int n, m;
int bcc_cnt;
int low[110];
int dfn[110];
stack<int> s;
int times = 0;
vector<int> e[110];
vector<int> bcc[110];
void dfs(int u, int fa) {
	low[u] = dfn[u] = ++times;
	s.push(u);
	for (int v : e[u]) {
		if (dfn[v] == 0) {
			dfs(v, u);
			low[u] = min(low[u], low[v]);
		} else if (dfn[v] < dfn[u] && fa != v) {
			low[u] = min(low[u], dfn[v]);
		}
	}
	if (low[u] == dfn[u]) {
		++bcc_cnt;
		while (1) {
			bcc[bcc_cnt].push_back(s.top());
			if (s.top() == u) {
				s.pop();
				break;
			}
			s.pop();
		}
	}
}
int main() {
	cin >> n >> m;
	for (int i = 0; i < m; ++i) {
		int u, v;
		cin >> u >> v;
		e[u].push_back(v);
		e[v].push_back(u);
	}
	dfs(1, 0);
	cout << bcc_cnt << endl;
	for (int i = 1; i <= bcc_cnt; ++i) {
		for (int j = 0; j < bcc[i].size(); j++) {
			cout << bcc[i][j] << " ";
		}
		cout << endl;
	}
	return 0;
}
