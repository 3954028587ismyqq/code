#include <iostream>
#include <cmath>
#include <cstring>
using namespace std;
const int N = 210;
int g[N][N];
void Floyd(int n) {
	for (int k = 1; k <= n; k++) {
		for (int i = 1; i <= n; i++) {
			for (int j = 1; j <= n; j++) {
				g[i][j] = min(g[i][j], g[i][k] + g[k][j]);
			}
		}
	}
}
int main() {
	memset(g, 0x3f, sizeof(g));
	for (int i = 0; i < N; i++) {
		g[i][i] = 0;
	}
	int n, m, q;
	int u, v, w;
	cin >> n >> m >> q;
	for (int i = 0; i < m; i++) {
		cin >> u >> v >> w;
		g[u][v] = min(g[u][v], w);
	}
	Floyd(n);
	while (q--) {
		cin >> u >> v;
		if (g[u][v] >= 1061109567 / 2) cout << "impossible\n";
		else cout << g[u][v] << endl;
	}
	return 0;
}
