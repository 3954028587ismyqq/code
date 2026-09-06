#include <iostream>
using namespace std;

const int mod = 1e9 + 7;


int n, m, k;
int a[900][900];
int dp[2][2][20][2];
int main() {
	cin >> n >> m >> k;
	k++;
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= m; j++) {
			cin >> a[i][j];
			dp[i & 1][j & 1][a[i][j] % k][0] = 1;
		}
	}
	long long ans = 0;
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= m; j++) {
			for (int h = 0; h <= k; h++) {
				dp[i & 1][j & 1][h][0] = (dp[i & 1][j & 1][h][0] + dp[~i & 1][j & 1][(h - a[i][j] + k) % k][1]) % mod;
				dp[i & 1][j & 1][h][0] = (dp[i & 1][j & 1][h][0] + dp[i & 1][~j & 1][(h - a[i][j] + k) % k][1]) % mod;
				dp[i & 1][j & 1][h][1] = (dp[i & 1][j & 1][h][1] + dp[~i & 1][j & 1][(h + a[i][j]) % k][0]) % mod;
				dp[i & 1][j & 1][h][1] = (dp[i & 1][j & 1][h][1] + dp[i & 1][~j & 1][(h + a[i][j]) % k][0]) % mod;
				if (h == 0) {
//					printf("(%d, %d):%d\n", i, j, dp[i & 1][j & 1][0][1]);
					ans = (ans + dp[i & 1][j & 1][0][1]) % mod;
				}
			}
		}
	}
	cout << ans / 3 << endl;
	return 0;
}
