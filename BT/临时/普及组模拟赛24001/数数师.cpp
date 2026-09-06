#include <iostream>
#include <cstring>
using namespace std;


long long n, m, k;
long long dp[2010], s[2010], G[2010][2];
const int mod = 998244353;
long long f(long long x) {
	memset(dp, 0, sizeof(dp));
	dp[0] = 1;
	for (int i = 1; i <= n; i++) {
		for (int j = 0; j <= x; j++) s[j] = 0;
		for (int j = 1; j <= x; j++) dp[j] = (dp[j] + dp[j - 1]) % mod;
		for (int j = -m; j <= x; j++) s[max(j, 0)] = (s[max(j, 0)] + dp[min(j + m, x)] - (j - m <= 0 ? 0 : dp[j - m - 1]));
		for (int j = 0; j <= x; j++) dp[j] = s[j];
	}
	long long ans = 0;
	for (int i = 0; i <= x; i++) {
		ans += dp[i];
	}
	return ans;
}
int main() {
	cin >> n >> m >> k;
	if (k <= 0) {
		if (m < -k) {
			cout << 0 << endl;
			return 0;
		}
		int x = k + m + 1;
		G[0][0] = 1;
		for (int i = 1; i <= n; i++) {
			G[i][1] = (G[i - 1][1] * x % mod + G[i - 1][0]) % mod;
			G[i][0] = (G[i - 1][0] * (x - 1)) % mod;
		}
		cout << G[n][1] << endl;
		return 0;
	}
	cout << ((f(k) - f(k - 1)) % mod + mod) % mod;
	return 0;
}
