#include <iostream>
using namespace std;
using ull = unsigned long long;

const ull mod = 1000000007;


ull n, m;
ull dp[5010][5010];
int main() {
	cin >> n >> m;
	for (int i = 1; i <= n; i++) {
		dp[i][1] = m;
	}
	for (int i = 2; i <= n; i++) {
		for (int j = 2; j <= n; j++) {
			ull temp = dp[i - 1][j] * j % mod;
			temp = (temp + dp[i - 1][j - 1] * (m - j + 1) % mod) % mod;
			dp[i][j] = temp;
		}
	}
	cout << dp[n][m] << endl;
	return 0;
}
