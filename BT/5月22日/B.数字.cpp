#include <iostream>
using namespace std;


string s;
int n, ans;
char a[5010];
bool dp[5010][5010];
int main() {
	cin >> s;
	n = s.size();
	for (int i = 0; i < n; i++) {
		a[i + 1] = s[i] - '0';
	}
	n = s.size();
	for (int l = 2; l <= n; l++) {
		for (int i = 1; i + l - 1 <= n; i++) {
			int j = i + l - 1;
			if (a[i] > a[j]) {
				dp[i][j] = true;
				ans++;
			} else if (a[i] == a[j]) {
				dp[i][j] = dp[i + 1][j - 1];
				ans += dp[i][j];
			}
		}
	}
	cout << ans << endl;
	return 0;
}
