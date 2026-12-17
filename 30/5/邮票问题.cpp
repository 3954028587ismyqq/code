#include <cstring>
#include <iostream>
#include <algorithm>
using namespace std;


int m, n, v = 0, maxa;
int a[110];
int dp[25510];
int main() {
	cin >> m >> n;
	for (int i = 1; i <= m; i++) {
		cin >> a[i];
	}
	sort(a + 1, a + m + 1);
	memset(dp, 127, sizeof(dp));
	dp[0] = 0;
	maxa = a[m] * n;
	for (int i = 1; i <= m; i++) {
		for (int j = a[i]; j <= maxa; j++) {
			if (dp[j - a[i]] + 1 <= n) {
				dp[j] = min(dp[j - a[i]] + 1, dp[j]);
			}
		}
	}
	int ans = 0;
	for (int i = 1; i <= maxa; i++) {
		if (dp[i] <= n) {
			ans++;
		} else {
			break;
		}
	}
	cout << ans << endl;
	return 0;
}
