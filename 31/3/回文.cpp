#include <iostream>
using namespace std;


char c;
int x, y, n, m;
int dp[2010][2010], w[30];
string s;
int main() {
	cin >> n >> m;
	cin >> s;
	for (int i = 1; i <= n; i++) {
		cin >> c >> x >> y;
		w[c - 'a'] = min(x, y);
	}
	for (int i = m - 1; i >= 0; i--) {
		for (int j = i + 1; j < m; j++) {
			if (s[i] == s[j]) {
				dp[i][j] = dp[i + 1][j - 1];
				continue;
			}
			x = dp[i + 1][j] + w[s[i] - 'a'];
			y = dp[i][j - 1] + w[s[j] - 'a'];
			dp[i][j] = min(x, y);
		}
	}
	cout << dp[0][m - 1] << endl;
	return 0;
}
