#include <iostream>
#include <cstring>
#include <algorithm>
using namespace std;


const int INF = 0x3f3f3f3f;
int n, m, ans;
int tri[] {0, 1, 3, 9, 27, 81, 243, 729, 2187, 6561, 19683, 59049};
int dig[60000][11];
int edge[11][11], dp[60000][11];

void init() {
	for (int i = 0; i < 59050; i++) {
		int t = i;
		for (int j = 1; j <= 10; j++) {
			dig[i][j] = t % 3;
			t /= 3;
			if (t == 0) break;
		}
	}
}

void solve() {
	memset(dp, 0x3f, sizeof(dp));
	for (int i = 1; i <= n; i++) {
		dp[tri[i]][i] = 0;
	}
	ans = INF;
	for (int s = 0; s < tri[n + 1]; s++) {
		bool visit_all = true;
		for (int u = 1; u <= n; u++) {
			if (dig[s][u] == 0) {
				visit_all = false;
			} else {
				for (int v = 1; v <= n; v++) {
					if (edge[u][v] != INF && dig[s][v] != 0) {
						dp[s][u] = min(dp[s][u], dp[s - tri[u]][v] + edge[u][v]);
					}
				}
			}
		}
		if (visit_all) {
			for (int u = 1; u <= n; u++) {
				ans = min(ans, dp[s][u]);
			}
		}
	}
}

int main() {
	init();
	while (~scanf("%d%d", &n, &m)) {
		memset(edge, 0x3f, sizeof(edge));
		while (m--) {
			int a, b, c;
			cin >> a >> b >> c;
			edge[a][b] = edge[b][a] = min(edge[a][b], c);
		}
		solve();
		cout << (ans == INF ? -1 : ans) << endl;
	}
	return 0;
}
