#include <algorithm>
#include <iostream>
#include <cstring>
using namespace std;


struct Edge {
	int v, w, next;
} e[2020];
int tot, m, n, k;
int h[1010], f[1010][1010][2], tmp[1010][2];

inline void add(int u, int v, int w) {
	e[++tot] = (Edge) {
		v, w, h[u]
	};
	h[u] = tot;
}

void dfs(int u, int fa) {
	f[u][0][0] = 0;
	f[u][1][1] = 0;
	for (int i = h[u]; i; i = e[i].next) {
		int  v = e[i].v, w = e[i].w;
		if (v == fa) continue;
		dfs(v, u);
		memcpy(tmp, f[u], sizeof(f[u]));
		memset(f[u], 0x3f, sizeof(f[u]));
		for (int j = 0; j <= k; j++) {
			for (int t = 0; t <= j; t++) {
				f[u][j][0] = min({
					f[u][j][0],
					f[v][t][0] + tmp[j - t][0] + (m == 2) * w,
					f[v][t][1] + tmp[j - t][0]
				});
				f[u][j][1] = min({
					f[u][j][1],
					f[v][t][1] + tmp[j - t][1] + w,
					f[v][t][0] + tmp[j - t][1]
				});
			}
		}
	}
}

int main() {
	memset(f, 0x3f, sizeof(f));
	cin >> n >> m >> k;
	for (int i = 1; i < n; i++) {
		int u, v, w;
		cin >> u >> v >> w;
		add(u, v, w);
		add(v, u, w);
	}
	if (n - k < m - 1) {
		cout << -1 << endl;
		return 0;
	}
	dfs(1, 0);
	cout << f[1][k][1] << endl;
	return 0;
}
