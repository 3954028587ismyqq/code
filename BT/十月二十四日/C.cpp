#include <iostream>
#include <cstring>
using namespace std;


int n;
string s;
int dp[310][310];
int main() {
	cin >> s;
	n = s.size();
	s = " " + s;
	for (int i = 1; i <= n; i++) dp[i][i] = 1;
	for (int len = 2; len <= n; len++) {  // 按区间长度递增
		for (int i = 1; i + len - 1 <= n; i++) {
			int j = i + len - 1;
			dp[i][j] = len;
			for (int k = i; k < j; k++) {
				if ((s[k] == '(' && s[j] == ')') || (s[k] == '[' && s[j] == ']')) {
					dp[i][j] = min(dp[i][j], dp[i][k - 1] + dp[k + 1][j - 1]);
				} else {
					dp[i][j] = min(dp[i][j], dp[i][k] + dp[k + 1][j]);
				}
			}
		}
	}
//	for (int i = 1; i <= n; i++) {
//		for (int j = 1; j <= n; j++) {
//			cout << dp[i][j] << " ";
//		}
//		cout << endl;
//	}
	cout << dp[1][n] << endl;
	return 0;
}
