#include <iostream>
using namespace std;


long long dp[105][105];
int main() {
	long long n, cx, cy;
	// n, m 是棋盘大小，cx, cy 是马的位置
	cin >> n;
	for (long long i = 1; i <= n; i++) {
		for (long long j = 1; j <= n; j++) {
			cin >> dp[i][j];
		}
	}
	for (long long i = 1; i <= n; i++) {
		for (long long j = 1; j <= n; j++) {
			if (i == 1 && j == 1) {
				continue;
			} else if (i == 1) {
				dp[i][j] += dp[i][j - 1];
			} else if (j == 1) {
				dp[i][j] += dp[i - 1][j];
			} else {
				dp[i][j] += min(dp[i - 1][j], dp[i][j - 1]);
			}
		}
	}
	cout << dp[n][n] << endl;
	return 0;
}
