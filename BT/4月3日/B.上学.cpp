#include <iostream>
using namespace std;

const int mod = 10007;


int n;
int dp[100010][2];
int main() {
	cin >> n;
	dp[0][0] = 1;
	dp[1][0] = 1;
	for (int i = 2; i <= n; i++) {
		dp[i][0] = (dp[i - 1][0] + dp[i - 1][1]) % mod;
		dp[i][1] = dp[i - 2][0] % mod;
	}
	cout << dp[n][0] + dp[n][1] << endl;
	return 0;
}
