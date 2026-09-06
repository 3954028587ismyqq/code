#include <iostream>
#include <cstring>
using namespace std;


int n, v = 0;
int a[200];
int dp[2][500010];
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
		v += a[i];
	}
	memset(dp, 128, sizeof(dp));
	dp[0][0] = dp[1][0] = 0;
	for (int i = 1; i <= n; i++) {
		for (int j = v; j >= 0; j--) {
			dp[i & 1][j] = max(dp[i & 1][j], dp[~i & 1][j]);
			if (j + a[i] <= v) {
				dp[i & 1][j] = max(dp[i & 1][j], dp[~i & 1][j + a[i]]);
			}
			if (j - a[i] >= 0) {
				dp[i & 1][j] = max(dp[i & 1][j], dp[~i & 1][j - a[i]] + a[i]);
			}
			if (j < a[i]) {
				dp[i & 1][j] = max(dp[i & 1][j], dp[~i & 1][a[i] - j] + j);
			}
		}
	}
	if (dp[n & 1][0] == 0) {
		cout << -1 << endl;
	} else {
		cout << dp[n & 1][0] << endl;
	}
	return 0;
}
