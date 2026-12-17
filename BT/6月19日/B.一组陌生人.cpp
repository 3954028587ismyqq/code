#include <iostream>
#include <cstring>
using namespace std;


int t, n, m;
int ans, maxn;
int vis[500010];
int col[710][710];
int main() {
	cin >> t;
	while (t--) {
		cin >> n >> m;
		ans = maxn = 0;
		memset(vis, 0, sizeof(vis));
		for (int i = 1; i <= n; i++) {
			for (int j = 1; j <= m; j++) {
				cin >> col[i][j];
				if (!vis[col[i][j]]) {
					if (!maxn) maxn = 1;
					vis[col[i][j]] = 1;
					ans++;
				}
				if (col[i - 1][j] == col[i][j] || col[i][j - 1] == col[i][j]) {
					if (vis[col[i][j]] != 2) {
						vis[col[i][j]] = 2;
						maxn = 2;
						ans++;
					}
				}
			}
		}
//		printf("\033[32m");
		cout << ans - maxn << endl;
//		printf("\033[0m");
	}
	return 0;
}
