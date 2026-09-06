#include <iostream>
#include <cstring>
using namespace std;


int n, m, t;
int g[310][310];
int main() {
	memset(g, 0x3f, sizeof(g));
	cin >> n >> m >> t;
	for (int i = 1; i <= m; i++) {
		int u, v, w;
		scanf("%d%d%d", &u, &v, &w);
		g[u][v] = w;
	}
	for (int k = 1; k <= n; k++) {
		for (int i = 1; i <= n; i++) {
			for (int j = 1; j <= n; j++) {
				g[i][j] = min(g[i][j], max(g[i][k], g[k][j]));
			}
		}
	}
	while (t--) {
		int u, v;
		scanf("%d%d", &u, &v);
		if (g[u][v] == 1061109567) printf("-1\n");
		else printf("%d\n", g[u][v]);
	}
	return 0;
}
