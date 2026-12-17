#include <iostream>
#include <cstring>
#include <algorithm>
using namespace std;


int n, v;
int dp[21][1010];
int w[21], c[21];
int main() {
	cin >> n >> v;
	for (int i = 1; i <= n; ++i) {
		cin >> w[i] >> c[i];
	}
	for (int i = 1; i <= n; ++i) {
		for (int j = 0; j <= v; ++j) {
			for (int k = 0;; ++k) {
				if (j >= c[i] * k) {
					dp[i][j] = max(dp[i][j], dp[i - 1][j - c[i] * k] + w[i] * k);
				} else {
					break;
				}
			}
		}
	}
	cout << dp[n][v] << endl;
	return 0;
}
