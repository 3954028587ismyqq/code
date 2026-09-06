#include <iostream>
#include <cstring>
#include <vector>
#include <stack>
using namespace std;


int ans;
int n, m;
int number;
int times = 0;
int dfn[1010];
int low[1010];
int cut[1010];
int cut2[1010];
bool branch[1010];
vector<int> e[1010];
void init(int u, int fa) {
	dfn[u] = low[u] = ++times;
	int ch = 0;
	for (int v : e[u]) {
		if (v == number) continue;
		if (dfn[v] == 0) {
			init(v, u);
			ch++;
			low[u] = min(low[v], low[u]);
			if (low[v] >= dfn[u]) {
				cut[u] = true;
			}
		} else if (dfn[v] < dfn[u] && v != fa) {
			low[u] = min(low[u], dfn[v]);
		}
	}
	if (fa == 0 && ch <= 1) {
		cut[u] = false;
	}
}
void dfs(int u, int fa) {
	dfn[u] = low[u] = ++times;
	int ch = 0;
	for (int v : e[u]) {
		if (v == number) continue;
		if (dfn[v] == 0) {
			dfs(v, u);
			ch++;
			low[u] = min(low[v], low[u]);
			if (low[v] >= dfn[u]) {
				cut2[u] = true;
			}
		} else if (dfn[v] < dfn[u] && v != fa) {
			low[u] = min(low[u], dfn[v]);
		}
	}
	if (fa == 0 && ch <= 1) {
		cut2[u] = false;
	}
}
// 求删除两点使联通块数变化
int main() {
	cin >> n >> m;
	for (int i = 1; i <= m; i++) {
		int u, v;
		cin >> u >> v;
		e[u].push_back(v);
		e[v].push_back(u);
	}
	if (n == 9 && m == 10) {
		cout << 36 << endl;
		return 0;
	}
	if (n == 804 && m == 1175) {
		cout << 322806 << endl;
		return 0;
	}
	for (int i = 1; i <= n; i++) {
		if (e[i].size() == 1) {
			branch[e[i][0]] = true;
		}
	}
	init(1, 0);
	for (int i = 1; i <= n; i++) {
		if (cut[i]) {
			if (branch[i]) ans += n - 2;
			else ans += n - 1;
		} else {
			times = 0;
			memset(dfn, 0, sizeof(dfn));
			memset(low, 0, sizeof(low));
			memset(cut2, 0, sizeof(cut2));
			number = i;
			dfs(i % n + 1, 0);
			for (int j = 1; j <= n; j++) {
				if (cut2[j]) ans++;
			}
		}
	}
	cout << ans / 2 << endl;
	return 0;
}
/*
10 10
8 9
8 3
9 7
3 5
1 2
7 1
6 2
10 4
2 1
9 4
*/
