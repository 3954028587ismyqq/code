#include <iostream>
using namespace std;

int mod = 1000000007;


int n, m, ans = 0;
int dp[5005][5005][2];
int main() {
	cin >> n >> m;
	dp[1][1][1] = dp[1][0][0] = 1;
	for (int i = 2; i <= n; i++) {
		for (int j = 0; j <= i; j++) {
			dp[i][j][0] = (dp[i - 1][j][0] + dp[i - 1][j][1]) % mod;
			dp[i][j][1] = (dp[i - 1][j][0] + dp[i - 1][j - 1][1]) % mod;
		}
	}
	cout << (dp[n][m][0] + dp[n][m][1]) % mod << endl;
	return 0;
}
