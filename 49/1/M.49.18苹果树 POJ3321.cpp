#include <iostream>
#include <vector>
using namespace std;


int n, m;
int a[1000010];
int fa[1000010];
int sum[1000010];
int stat[1000010];
vector<int> e[1000010];
void dfs(int u, int last) {
	fa[u] = last, sum[u] = 1;
	for (int v : e[u]) {
		if (v == last) continue;
		dfs(v, u);
		sum[u] += sum[v];
	}
}
int main() {
	cin >> n >> m;
	for (int i = 1; i <= n - 1; i++) {
		stat[i] = -1;
		int u, v;
		cin >> u >> v;
		e[u].push_back(v);
		e[v].push_back(u);
	}
	for (int i = 1; i <= m; i++) {
		char c;
		int y;
		cin >> c >> y;
		if (c == 'Q') {
			cout << sum[y] << endl;
		}
		if (c == 'C') {
			int t = stat[y];
			while (fa[y] != y) {
				sum[y] += t;
				y = fa[y];
			}
			sum[1] += t;
			stat[y] *= -1;
		}
	}
	return 0;
}
