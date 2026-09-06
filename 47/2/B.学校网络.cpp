#include <iostream>
#include <vector>
#include <stack>
using namespace std;


int n, c;
int times;
stack<int> s;
int in[10010];
int dfn[10010];
int low[10010];
int scc[10010];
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
			s.pop();
		}
	}
}
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		int v;
		while (cin >> v && v != 0) {
			e[i].push_back(v);
//			printf("\033[32m%d %d\033[0m\n", i, v);
		}
	}
	for (int i = 1; i <= n; i++) {
		if (dfn[i] == 0) {
			dfs(i);
		}
	}
	for (int u = 1; u <= n; u++) {
		for (int v : e[u]) {
			if (scc[u] != scc[v]) {
				e2[scc[u]].push_back(scc[v]);
				in[scc[v]]++;
			}
		}
	}
//	cout << c << endl;
	int c1, c2;
	c1 = c2 = 0;
	for (int i = 1; i <= c; i++) {
		if (in[i] == 0) c1++;
		if (e2[i].size() == 0) c2++;
	}
	cout << c1 << endl;
	cout << max(c1, c2) << endl;
}
/*
13
0
0
0
7 1 12 2 0
0
2 10 12 8 4 1 9 0
0
0
0
6 12 0
0
0
12 7 10 11 4 3 9 0
*/
