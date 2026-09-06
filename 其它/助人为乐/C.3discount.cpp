#include<bits/stdc++.h>
using namespace std;


int n, x;
int a[505];
int b[505];
int w[505];
int sum;
int dp[20005];
int main() {
	cin >> n >> x;
	for (int i = 1; i <= n; i++) {
		cin >> a[i] >> b[i] >> w[i];
		// 不用abs, a[i]可能真的为负
		a[i] = b[i] * 2 - a[i];
		if (a[i] < 0) {
			// 负数代价自动选择
			x -= a[i];
			sum += w[i];
			n--, i--;
		}
	}
	for (int i = 1; i <= n; i++) {
		cout << a[i] << " " << w[i] << endl;
	}
	for (int i = 1; i <= n; i++) {
		for (int j = x; j >= a[i]; j--) {
			dp[j] = max(dp[j], dp[j - a[i]] + w[i]);
		}
	}
	// 以防万一
	int ans = 0;
	for (int i = 0; i <= x; i++) {
		ans = max(ans, dp[i]);
	}
	cout << ans + sum << endl;
	return 0;
}
