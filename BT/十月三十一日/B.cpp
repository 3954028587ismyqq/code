#include <iostream>
using namespace std;


int n;
int a[100010];
int dp[100010][2];
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
		dp[i][0] = max(dp[i - 1][1], dp[i - 1][0] + a[i]);
		dp[i][1] = dp[i - 1][0] + a[i] * 2;
	}
//	for (int i = 1; i <= n; i++) cout << dp[i][0] << " " << dp[i][1] << endl;
	cout << max(dp[n][0], dp[n][1]) << endl;
	return 0;
}
