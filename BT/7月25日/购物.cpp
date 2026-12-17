#include <iostream>
using namespace std;


long long sum, minn = 1e10, sv, ans = 0;
long long dp[150 * 5][150], n, w[150], v[150];
int main() {
	cin >> n >> sum;
	for (long long i = 1; i <= n; i++) {
		cin >> v[i] >> w[i];
		minn = min(minn, v[i]);
		sv += v[i];
	}

	minn--;
	for (long long i = 1; i <= n; i++)
		v[i] -= minn;
	sv -= n * minn;

	for (long long i = 1; i <= n; i++) {
		for (long long j = sv; j >= v[i]; j--) {
			for (long long k = n; k >= 1; k--) {
				if (j + k * minn <= sum) {
					dp[j][k] = max(dp[j][k], dp[j - v[i]][k - 1] + w[i]);
				}
			}
		}
	}

	for (long long j = 1; j <= sv; j++) {
		for (long long i = 1; i <= n; i++) {
			ans = max(ans, dp[j][i]);
		}
	}
	cout << ans;
	return 0;
}

