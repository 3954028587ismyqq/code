#include <iostream>
#include <cstring>
using namespace std;


int n, k;
int a[150], b[150], m[150];
int dp[150][110010];
int main() {
	memset(dp, -1, sizeof(dp));
	dp[0][10000] = 0;
	cin >> n >> k;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
	}
	for (int i = 1; i <= n; i++) {
		cin >> b[i];
		m[i] = k * b[i] - a[i];
	}
	for (int i = 1; i <= n; i++) {
		for (int j = 110000; j >= 0; j--) {
			if (j - m[i] <= 110000 && j - m[i] >= 0) {
				if (dp[i - 1][j - m[i]] == -1) {
					dp[i][j] = dp[i - 1][j];
				} else {
					dp[i][j] = max(dp[i - 1][j], dp[i - 1][j - m[i]] + a[i]);
				}
			}
		} 
	}
	if (dp[n][10000]) {
		cout << dp[n][10000] << endl;
	} else {
		cout << -1 << endl;
	}
	return 0;
}
