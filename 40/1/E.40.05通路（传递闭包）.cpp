#include <iostream>
using namespace std;
bool g[105][105];
int main() {
	int n, m, u, v;
	cin >> n >> m;
	for (int i = 1; i <= n; i++) {
		g[i][i] = 1;
	}
	for (int i = 0; i < m; i++) {
		cin >> u >> v;
		g[u][v] = 1;
	}
	for (int k = 1; k <= n; k++) {
		for (int i = 1; i <= n; i++) {
			for (int j = 1; j <= n; j++) {
				g[i][j] |= g[i][k] & g[k][j];
			}
		}
	}
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= n; j++) {
			cout << g[i][j] << " ";
		}
		cout << endl;
	}
	return 0;
}
