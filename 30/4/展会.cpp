#include <iostream>
#include <cstring>
using namespace std;


int n, ans = 0;
int s[405], f[405];
int dp[900005];
int main() {
	memset(dp, -0x3f, sizeof(dp));
	cin >> n;
	for (int i = 1; i <= n; i++) {
		cin >> s[i] >> f[i];
	}
	dp[400000] = 0;
	for (int i = 1; i <= n; i++) {
		if (s[i] >= 0) {
			for (int j = 800000; j >= s[i]; j--) {
				dp[j] = max(dp[j], dp[j - s[i]] + f[i]);
			}
		} else {
			for (int j = 0; j <= 800000 + s[i]; j++) {
				dp[j] = max(dp[j], dp[j - s[i]] + f[i]);
			}
		}
	}
	for (int i = 400000; i <= 800000; i++) {
		if (dp[i] >= 0) {
			ans = max(ans, i + dp[i] - 400000);
		}
	}
	printf("%d\n", ans);
	return 0;
}
