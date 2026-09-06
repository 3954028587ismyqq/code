#include <iostream>
using namespace std;


const int mod = 1e9 + 7;
int n, a, b, c;
int dp[200005];
int main() {
	cin >> n >> a >> b >> c;
	dp[n] = 1; //初始化
	for (int i = n; i > c; i--) {
		if (i - a <= c) dp[c] = (dp[c] + dp[i]) % mod;
		else dp[i - a] = (dp[i - a] + dp[i]) % mod;
		if (i - b <= c) dp[c] = (dp[c] + dp[i]) % mod;
		else dp[i - b] = (dp[i - b] + dp[i]) % mod;
	}
	cout << dp[c] << endl;
	return 0;
}

