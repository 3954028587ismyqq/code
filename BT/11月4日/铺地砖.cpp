#include <iostream>
using namespace std;


const long long mod = 1'000'000'007;

int n;
int dp[100010][2][2];
int main() {
	cin >> n;
	dp[0][0] = -1;
	for (int i = 1; i <= n; i++) {
		dp[i][0] = (i == 1 ? 1 : dp[i - 1][0] + dp[i - 2][0] + 1) % mod;
		dp[i][1] = (dp[i][0] + dp[i - 1][1] + 1) % mod;
	}
//	for (int i = 1; i <= n; i++) cout << dp[i][0] << " "; cout << endl;
//	for (int i = 1; i <= n; i++) cout << dp[i][1] << " "; cout << endl;
	cout << dp[n][1] << endl;
	return 0;
}
/*
1 1 1
1 2 2
2 2 1
*/
