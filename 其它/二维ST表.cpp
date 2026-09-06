#include <iostream>
#include <cmath>
using namespace std;


int n, b, k, x, x1, y1, x2, y2;
int maxx[300][10][300][10]; // dp[i][j][x][y] : (i, i + 2 ^ j) ~ (x, x + 2 ^ y)的最大值
int minn[300][10][300][10]; // i, i + 2 ^ j 的最小值
int logg[50005];
int main() {
	cin >> n >> b >> k;
	logg[0] = -1;
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= n; j++) {
			cin >> x;
			logg[i] = logg[i >> 1] + 1;
			minn[i][0][j][0] = maxx[i][0][j][0] = x;
		}
	}
	// 第一维度转移：dp[i][j][x][y] = max(dp[i][j-1][x][y], dp[i+(1<<(j-1))][j-1][x][y])
	// 第二维度转移：dp[i][j][x][y] = max(dp[i][j][x][y-1], dp[i][j][x+(1<<(y-1))][y-1])
	// 列方向预处理
	for (int i = 0; i < n; ++i) {
		for (int k = 1; (1 << k) <= n; ++k) {
			for (int j = 0; j + (1 << k) - 1 < n; ++j) {
				maxx[i][0][j][k] = max(
				                   maxx[i][0][j][k - 1],
				                   maxx[i][0][j + (1 << (k - 1))][k - 1]
				                   );
				minn[i][0][j][k] = min(
				                   minn[i][0][j][k - 1],
				                   minn[i][0][j + (1 << (k - 1))][k - 1]
				                   );
			}
		}
	}

	// 行方向预处理
	for (int k = 1; (1 << k) <= n; ++k) {
		for (int i = 0; i + (1 << k) - 1 < n; ++i) {
			for (int l = 0; (1 << l) <= n; ++l) {
				for (int j = 0; j + (1 << l) - 1 < n; ++j) {
					maxx[i][k][j][l] = max(
					                   maxx[i][k - 1][j][l],
					                   maxx[i + (1 << (k - 1))][k - 1][j][l]
					                   );
					minn[i][0][j][k] = min(
					                   minn[i][0][j][k - 1],
					                   minn[i][0][j + (1 << (k - 1))][k - 1]
					                   );
				}
			}
		}
	}
	while (k--) {
		cin >> x1 >> y1;
		x2 = x1 + b;
		y2 = y1 + b;
		int k1 = log2(x2 - x1 + 1);
		int k2 = log2(y2 - y1 + 1);
		int max_val = max({
			maxx[x1][k1][y1][k2],
			maxx[x2 - (1 << k1) + 1][k1][y1][k2],
			maxx[x1][k1][y2 - (1 << k2) + 1][k2],
			maxx[x2 - (1 << k1) + 1][k1][y2 - (1 << k2) + 1][k2]
		});
		int min_val = min({
			minn[x1][k1][y1][k2],
			minn[x2 - (1 << k1) + 1][k1][y1][k2],
			minn[x1][k1][y2 - (1 << k2) + 1][k2],
			minn[x2 - (1 << k1) + 1][k1][y2 - (1 << k2) + 1][k2]
		});
		cout << maxx - minn << endl;
	}
	return 0;
}
