#include <iostream>
using namespace std;


int n, t, x;
bool dp[310][30010];
int main() {
	cin >> n >> t;
	dp[0][0] = 1;
	for (int i = 1; i <= n; i++) {
		cin >> x;
		for (int j = 0; j <= t; j++) {
			dp[i][j] = dp[i - 1][j];
			if (j >= x) dp[i][j] |= dp[i - 1][j - x];
		}
	}
	cout << (dp[n][t] ? "Yes" : "No") << endl;
	return 0;
}
