#include <iostream>
#include <cstring>
#include <algorithm>
using namespace std;


int n, v;
int dp[21][1010];
int w[21], c[21];
int main() {
	cin >> n >> v;
	for (int i = 1; i <= n; i++) {
		cin >> w[i] >> c[i];
	}
	for (int i = 1; i <= n; i++) {
		for (int j = 0; j <= v; j++) {
			if (j >= c[i]) {
				dp[i][j] = max(dp[i - 1][j], dp[i - 1][j - c[i]] + w[i]);
			} else {
				dp[i][j] = dp[i - 1][j];
			}
		}
	}
	cout << dp[n][v] << endl;
	return 0;
}
