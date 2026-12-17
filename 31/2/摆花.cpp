#include <iostream>
#include <cstring>
using namespace std;


int n, m;
int a[200];
int dp[200][200];
int main() {
	cin >> n >> m;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
	}
	dp[0][0] = 1;
	for (int i = 1; i <= n; i++) {
		for (int j = m; j >= 0; j--) {
			for (int k = 0; k <= min(j, a[i]); k++) {
				dp[i][j] += dp[i - 1][j - k];
				dp[i][j] %= 1000007;
			}
		}
	}
	cout << dp[n][m] << endl;
	return 0;
}
