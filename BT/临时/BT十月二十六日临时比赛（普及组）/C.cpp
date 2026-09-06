#include <iostream>
using namespace std;


int n, k;
int a[1010][1010];
int dp[1010][1010];
int l, r, ans, mid, maxn;
bool cheak(int x) {
	for (int i = 1 ; i <= n; i++) {
		for (int j = 1; j <= n; j++) {
			dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]) + (a[i][j] >= x);
//			if (x == 46) cout << dp[i][j] << " ";
		}
//		if (x = 46) cout << endl;
	}
	return dp[n][n] >= k;
}
int main() {
	cin >> n >> k;
	maxn = 0;
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= n; j++) {
			cin >> a[i][j];
			maxn = max(a[i][j], maxn);
		}
	}
	l = 1, r = maxn;
	while (l <= r) {
//		cout << l << " " << r << endl;
		mid = (l + r) >> 1;
		if (cheak(mid)) {
			ans = mid;
			l = mid + 1;
		} else {
			r = mid - 1;
		}
	}
	cout << ans << endl;
	return 0;
}
