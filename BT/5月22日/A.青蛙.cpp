#include <iostream>
#include <cstring>
using namespace std;


int n;
int a[110];
int dp[110];
int main() {
	memset(dp, 0x3f, sizeof(dp));
	scanf("%d", &n);
	dp[1] = 0;
	for (int i = 1; i <= n; i++) {
		scanf("%d", a + i);
		for (int j = 1; j <= a[i] && i + j <= n; j++) {
			dp[i + j] = min(dp[i + j], dp[i] + 1);
		}
	}
	printf("%d", dp[n]);
	return 0;
}
