#include <iostream>
#include <cstring>
#include <vector>
#include <stack>
#include <set>
using namespace std;


int n, m;
int times;
int low[110];
int dfn[110];
int BccCnt, Break;
set<int> ans[1010];
vector<int> e[110];
stack<pair<int, int>> s;
void dfs(int u, int fa) {
	int ch = 0;
	dfn[u] = low[u] = ++times;
	for (const int& v : e[u]) {
		if (dfn[v] == 0) {
			s.push({u, v});
			dfs(v, u);
			ch++;
			low[u] = min(low[u], low[v]);
			if (low[v] >= dfn[u]) {
				Break++;
				BccCnt++;
				while (true) {
					auto[tu, tv] = s.top();
					s.pop();
					ans[BccCnt].insert(tu);
					ans[BccCnt].insert(tv);
					if (tu == u && tv == v) break;
				}
			}
		} else if (dfn[v] < dfn[u] && v != fa) {
			s.push({u, v});
			low[u] = min(low[u], dfn[v]);
		}
	}
	if (!fa && ch <= 1) {
		Break--;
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
	
	cout << BccCnt << "\n";
	for (int i = 1; i <= BccCnt; i++) {
		for (const int& it : ans[i]) {
			cout << it << " ";
		}
		cout << "\n";
	}
	return 0;
}
