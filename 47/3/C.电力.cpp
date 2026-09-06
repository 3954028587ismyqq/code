#include <iostream>
#include <cstring>
#include <vector>
using namespace std;


int dfn[10010];
int low[10010];
int times, root;
int n, m, s, ans;
vector<int> e[10010];
void tarjan(int u) {
	int cnt = 0;
	dfn[u] = low[u] = ++times;
	for (int v : e[u]) {
		if (!dfn[v]) {
			tarjan(v);
			low[u] = min(low[u], low[v]);
			if (low[v] >= dfn[u]) {
				cnt++;
			}
		} else {
			low[u] = min(low[u], dfn[v]);
		}
	}
	if (u != root && cnt > 0) {
		cnt++;
	}
	ans = max(ans, cnt);
}
int main() {
	while (cin >> n >> m && (n | m)) {
		// init begin
		for (int i = 0; i <= n - 1; i++) e[i].clear();
		memset(dfn, 0, sizeof(dfn));
		memset(low, 0, sizeof(low));
		ans = 1, times = 1, s = 0;
		// init end
		for (int i = 1; i <= m; i++) {
			int u, v;
			cin >> u >> v;
			e[u].push_back(v);
			e[v].push_back(u);
		}
		for (int i = 0; i <= n - 1; i++) {
			if (!dfn[i]) {
				s++, root = i;
				tarjan(i);
//				cout << i << " ";
			}
		}
//		cout << "\n";
//		printf("%d + %d - 1 = ", s, ans);
		cout << s + ans - 1 << endl;
	}
	return 0;
}
/*
*/
