#include <iostream>
using namespace std;


int n, a, b;
int dp[2010][2010];
int main() {
	n = 2000;
	for (int i = 0; i <= n; i++) {
		for (int j = 0; j <= i; j++) {
			if (!j) dp[i][j] = 1;
			else dp[i][j] = (dp[i - 1][j] + dp[i - 1][j - 1]) % int(1e9 + 7);
		}
	}
	scanf("%d", &n);
	for (int i = 1; i <= n; i++) {
		scanf("%d%d", &a, &b);
		printf("%d\n", dp[a][b]);
	}
	return 0;
}
