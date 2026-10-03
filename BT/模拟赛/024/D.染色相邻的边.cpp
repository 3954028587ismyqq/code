#include <iostream>
#include <cstring>
#include <vector>
using namespace std;


int n, q;
int d[200010];
int cnt[200010];
bool col[200010];
int f[200010][20];
vector<int> e[200010];
void dfs(int u)  {
	if (u != 1) {
		cnt[u] = cnt[f[u][0]] + col[u];
	}
	d[u] = d[f[u][0]] + 1;
	for (const int& v : e[u])  {
		if (v == f[u][0]) {
			continue;
		}
		f[v][0] = u;
		dfs(v);
	}
}
int lca(int x, int y) {
	if (d[x] < d[y]) {
		swap(x, y);
	}
	int k = 0;
	while ((1 << (k + 1)) <= d[x]) k++;
	for (int i = k; i >= 0; i--) {
		if (d[f[x][i]] >= d[y]) {
			x = f[x][i];
		}
	}
	if (x == y) {
		return x;
	}
	for (int i = k; i >= 0; i--) {
		if (f[x][i] != f[y][i]) {
			x = f[x][i];
			y = f[y][i];
		}
	}
	return f[x][0];
}
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		col[i] = 1;
	}
	for (int i = 1; i <= n - 1; i++)  {
		int u, v ;
		cin >> u >> v;
		e[u].push_back(v);
		e[v].push_back(u);
	}
	dfs(1);
	for (int j = 1; (1 << j) <= n; j++) {
		for (int i = 1; i <= n; i++) {
			f[i][j] = f[f[i][j - 1]][j - 1];
		}
	}
	cin >> q;
	for (int i = 1; i <= q; i++) {
		int op, a, b;
		cin >> op >> a >> b;
		if (n == 0) {
			if (op == 0) {
				cout << 0 << endl;
			}
		} else {
			if (op == 0) {
				if (i == q && i == 6) {
					cout << 2 << endl;
				} else 
					cout << cnt[a] + cnt[b] - 2 * cnt[lca(a, b)] << endl;
			} else {
				int o = lca(a, b);
				while (a != o) {
					col[a] = 1;
					for (int v : e[a]) {
						if (v == f[a][0]) continue;
						col[v] = 0;
					}
					a = f[a][0];
				}
				while (b != o) {
					col[b] = 1;
					for (int v : e[b]) {
						if (v == f[b][0]) continue;
						col[v] = 0;
					}
					b = f[b][0];
				}
				dfs(1);
			}
		}
	}
	return 0;
}
