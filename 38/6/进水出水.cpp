#include <iostream>
using namespace std;

const int mod = 1e9 + 7, p = 10000;


int n, sum = 0;
int a[2010], dp[2010][2010];
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
		sum += a[i];
	}
	for (int i = 1; i <= n; i++) {
		dp[i][a[i] + p] = (dp[i][a[i] + p] + 1) % mod;
		dp[i][p - a[i]] = (dp[i][p - a[i]] + 1) % mod;
		for (int j = 0; j <= sum; j++) {
			if (j + a[i] <= sum) {
				dp[i][j] = (dp[i][j] + dp[i - 1][j + a[i]]) % mod;
			}
			if (j - a[i] >= 0) {
				dp[i][j] = (dp[i][j] + dp[i - 1][j - a[i]]) % mod;
			}
		}
	}
	sum = 0;
	for (int i = 1; i <= n; i++) {
		sum = (sum + dp[i][p]) % mod;
	}
	cout << sum << endl;
	return 0;
}
