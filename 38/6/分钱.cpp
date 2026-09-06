#include <algorithm>
#include <iostream>
#include <cstring>
using namespace std;


int n, sum = 0;
int a[550];
int dp[550][100010];
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
		sum += a[i];
	}
	memset(dp, -0x3f, sizeof(dp));
	dp[0][0] = 0;
	for (int i = 1; i <= n; i++) {
		for (int j = 0; j <= sum; j++) {
			dp[i][j] = max({
				dp[i - 1][j],
				dp[i - 1][j + a[i]] + a[i],
				dp[i - 1][abs(j - a[i])] + a[i]
			});
		}
	}
	cout << sum - dp[n][0] / 2 << endl;
	return 0;
}
