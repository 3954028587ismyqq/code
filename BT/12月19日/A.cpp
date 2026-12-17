#include <iostream>
using namespace std;


int n, ans;
int a[200010];
int dp[200010];
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
	}
	ans = -10000;
	for (int i = 1; i <= n; i++) {
		dp[i] = a[i] + max(dp[i - 1], 0);
		ans = max(ans, dp[i]);
	}
	cout << ans << endl;
	return 0;
}
