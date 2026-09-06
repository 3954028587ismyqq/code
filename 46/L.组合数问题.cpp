#include <iostream>
using namespace std;


int t, k, n, m;
int dp[2010][2010];
int sum[2010][2010];
int main() {
	scanf("%d %d", &t, &k);
	dp[0][0] = dp[1][0] = dp[1][1] = 1;
	for (int i = 2; i <= 2000; i++) {
		dp[i][0] = 1;
		for (int j = 1; j <= i; j++) {
			dp[i][j] = (dp[i - 1][j] % k + dp[i - 1][j - 1] % k) % k;
			sum[i][j] = sum[i - 1][j] + sum[i][j - 1] - sum[i - 1][j - 1] + (!dp[i][j]);
		}
		sum[i][i + 1] = sum[i][i];
	}
	for (int i = 1; i <= t; i++) {
		scanf("%d%d", &n, &m);
		if (m > n) printf("%d\n", sum[n][n]);
		else printf("%d\n", sum[n][m]);
	}
	return 0;
}
