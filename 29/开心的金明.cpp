#include <iostream>
using namespace std;


int n, m, f = 0;
int a[2000005], b[2000005];
int dp[2][2000005];
int main() {
	cin >> m >> n;
	for (int i = 1; i <= n; i++) {
		cin >> a[i] >> b[i];
	}
	for (int i = 1; i <= n; i++) {
		for (int j = 0; j <= m; j++) {
			if (j >= a[i]) {
				dp[f][j] = max(dp[1 - f][j], dp[1 - f][j - a[i]] + b[i]);
			} else {
				dp[f][j] = dp[1 - f][j];
			}
		}
		f = 1 - f;
	}
	cout << dp[1 - f][m] << endl;
	return 0;
}
