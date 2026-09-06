// 单向（下、右）动态规划 + 01背包
#include <iostream>
#include <cstring>
using namespace std;

const int N = 105;


bool dp[N][N][N]; // dp[x坐标][y坐标][体积]
int w[N][N];
int main() {
	int n, m, K;
	cin >> n >> m >> K;
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= m; j++) {
			cin >> w[i][j];
		}
	}
	for (int i = 0; i <= n; i++) {
		for (int j = 0; j <= m; j++) {
			dp[i][j][0] = 1;
		}
	}
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= m; j++) {
			for (int k = 1; k <= K; k++) {
				dp[i][j][k] = dp[i - 1][j][k] || dp[i][j - 1][k];
				if (k >= w[i][j]) {
					dp[i][j][k] = dp[i][j][k] || dp[i - 1][j][k - w[i][j]] || dp[i][j - 1][k - w[i][j]];
				}
			}
		}
	}
	for (int i = K; i >= 0; i--) {
		if (dp[n][m][i]) {
			cout << i << endl;
			break;
		}
	}
	return 0;
}
