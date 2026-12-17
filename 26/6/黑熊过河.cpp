#include <iostream>
using namespace std;


int p, q, n;
int a[1005], dp[1005];
int main() {
	cin >> p >> q >> n;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
	}
	dp[0] = p;
	dp[1] = dp[0] + a[1] - q;
	for (int i = 2; i <= n + 1; i++) {
		if (dp[i - 1] <= 0) {
			dp[i] = dp[i - 2] + a[i] - q;
		} else if (dp[i - 2] <= 0) {
			dp[i] = dp[i - 1] + a[i] - q;
		} else {
			dp[i] = max(dp[i - 1], dp[i - 2]) + a[i] - q;
		}
	}
	if (dp[n + 1] <= 0) {
		cout << "NO" << endl;
	} else {
		cout << dp[n + 1] << endl;
	}
	return 0;
}
