#include <cstring>
#include <iostream>
#include <algorithm>
using namespace std;

const int N = 60;


int n, m;
int a[N][N];
int dp[N][N];
int main() {
	cin >> n >> m;
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= m; j++) {
			cin >> a[i][j];
		}
	}
	memset(dp, -1, sizeof(dp));
	dp[1][1] = 0;
	for (int step = 3; step < n + m; step++) {
		for (int i = n - 1; i >= 1; i--) {
			for (int p = n; p >= i + 1; p--) {
				int v = max({
					dp[i][p],
					dp[i][p - 1],
					dp[i - 1][p],
					dp[i - 1][p - 1]
				});
				dp[i][p] = v + a[i][step - i] + a[p][step - p];
			}
		}
	}
	cout << dp[n - 1][n] << endl;
	return 0;
}
