#include <iostream>
#include <cmath>
#include <cstring>
using namespace std;
const int N = 101;
int g[N][N];
void Floyd(int n) {
	for (int k = 1; k <= n; k++) {
		for (int i = 1; i <= n; i++) {
			for (int j = 1; j <= n; j++) {
				g[i][j] = min(g[i][j], g[i][k] + g[k][j] + 1);
			}
		}
	}
}
int main() {
	memset(g, 0x3f, sizeof(g));
	for (int i = 0; i < N; i++) {
		g[i][i] = 0;
	}
	int n, m;
	int u, v;
	cin >> n >> m;
	for (int i = 0; i < m; i++) {
		cin >> u >> v;
		g[u][v] = g[v][u] = 0;
	}
	Floyd(n);
//	printf("\033[32m   ");
//	for (int i = 1; i <= min(9, n); i++) printf("%d  ", i);
//	for (int i = 10; i <= n; i++) printf("%d ", i);
//	printf("\n\033[0m");
	for (int i = 1; i <= n; i++) {
//		printf("\033[32m%d: \033[0m", i);
		for (int j = 1; j <= n; j++) {
			if (g[i][j] > 6) {
				cout << "No" << endl;
				return 0;
			}
//			if (g[i][j] > 6) printf("\033[31m");
//			printf("%d  \033[0m", g[i][j]);
		}
//		printf("\n");
	}
	cout << "Yes" << endl;
	return 0;
}
/*
20
25
1 5
1 6
6 7
6 2
5 9
1 8
6 4
6 3
10 20
20 19
19 16
16 11
20 18
10 17
19 13
19 12
10 15
10 14
8 13
18 17
19 8
3 7
8 5
15 18
7 11
*/
