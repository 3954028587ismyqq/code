#include <iostream>
using namespace std;


int t, n;
string s;
int dp[1000010][2];
int main() {
	cin >> t;
	while (t--) {
		cin >> n >> s;
		s = ' ' + s;
		dp[1][s[1] == '1'] = 0;
		dp[1][s[1] == '0'] = 1;
		for (int i = 1; i <= n; i++) {
			dp[i][0] = dp[i][s[i] == '0'];
			dp[i][1] = dp[i][s[i] == '1'];
		}
		cout << (dp[n][0] + dp[n][1]) % 998244353 << endl;
	}
	return 0;
}
