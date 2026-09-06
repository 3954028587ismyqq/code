#include <iostream>
#include <cstring>
#include <vector>
using namespace std;


int n, m, s;
int cut[200010];
int dfn[200010];
int low[200010];
int times, a, b;
vector<int> e[200010];
void tarjan(int u, int fa) {
	dfn[u] = low[u] = ++times;
	for (int v : e[u]) {
		if (!dfn[v]) {
			tarjan(v, u);
			low[u] = min(low[u], low[v]);
			if (low[v] >= dfn[u]) {
				if (u != a) {
					if (dfn[b] >= dfn[v]) {
						cut[u] = 1;
					}
				}
			}
		} else if (v != fa) {
			low[u] = min(low[u], dfn[v]);
		}
	}
}
int main() {
	cin >> n;
	int u, v;
	while (cin >> u >> v && (u | v)) {
		e[u].push_back(v);
		e[v].push_back(u);
	}
	cin >> a >> b;
	tarjan(a, 0);
	for (int i = 1; i <= n; i++) {
		if (cut[i]) {
			cout << i << endl;
			return 0;
		}
	}
	cout << "No solution" << endl;
	return 0;
}
