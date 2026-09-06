#include <iostream>
#include <cstring>
#include <cmath>
using namespace std;


int n, m;
int a[210];
int b[210][30];
int dp[210][50010];
int main() {
	memset(dp, 0x3f, sizeof(dp));
	scanf("%d %d", &n, &m);
	for (int i = 1; i <= n; i++) {
		scanf("%d", &a[i]);
		m -= a[i];
		b[i][1] = a[i] * 9;
		int bit = log10(a[i]);
		for (int j = 1; j <= 9; j++) {
			b[i][j << 1 | 1] = a[i] * 9 + j;
			b[i][j << 1] = j * pow(10, bit + 1);
		}
	}
	dp[0][0] = 0;
	for (int i = 1; i <= n; i++) {
		for (int j = 0; j <= m; j++) {
			dp[i][j] = dp[i - 1][j];
			for (int k = 1; k <= 19; k++) {
				if (j >= b[i][k]) {
					dp[i][j] = min(dp[i][j], dp[i - 1][j - b[i][k]] + 1);
				}
			}
		}
	}
	if (dp[n][m] == 0x3f3f3f3f) {
		printf("-1");
	} else {
		printf("%d", dp[n][m]);
	}
	return 0;
	
}
