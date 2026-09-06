#include <iostream>
using namespace std;


int n, k;
long long dp[150][150];
long long a[150];
int main() {
	cin >> n >> k;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
		a[i] += a[i - 1];
		dp[i][0] = a[i];
	}
	for (int i = 2; i <= n; i++) {
		for (int j = 1; j <= min(k, i - 1); j++) {
			for (int l = 2; l <= n; l++) {
				dp[i][j] = max(dp[i][j], dp[l - 1][j - 1] * (a[i] - a[l - 1]));
			}
		}
	}
	cout << dp[n][k] << endl;
	return 0;
}
