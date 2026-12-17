#include <iostream>
using namespace std;


long long n;
long long dp[1005];
int main() {
	cin >> n;
	dp[1] = 1;
	dp[2] = 2;
	for (int i = 3; i <= n; i++) {
		dp[i] = (dp[i - 1] + dp[i - 2]) % 100007;
	}
	cout << dp[n] << endl;
	return 0;
}
/*
 */
