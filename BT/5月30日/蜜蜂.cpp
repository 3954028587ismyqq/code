#include <iostream>
using namespace std;


int n;
int mod = 1'000'000'007;
int dp[1000005];
int main() {
	cin >> n;
	dp[0] = 1;
	dp[1] = 1;
	dp[2] = 2;
	dp[3] = 4;
	for (int i = 1; i <= n; i++) {
		dp[i] = (dp[i - 1] + dp[i - 2]) % mod + (dp[i - 3] + dp[i - 4]) % mod;
		dp[i] = dp[i] % mod;
	}
	cout << dp[n] << endl;
	return 0;
}
