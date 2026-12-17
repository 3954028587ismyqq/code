#include <algorithm>
#include <iostream>
#include <cstring>
using namespace std;


int n;
int a[110];
int dp[110][110];
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
	}
	memset(dp, 0x3f, sizeof(dp));
	dp[1][1] = (a[1] != 0);
	for (int i = 2; i <= n; i++) {
		dp[i][1] = dp[i - 1][1] + (a[i] != i - 1);
	}
	for (int i = 2; i <= n; i++) {
		for (int j = 2; j <= i; j++) {
			for (int k = j; k <= i; k++) {
				dp[i][j] = min({
					dp[i][j],
					dp[i - 1][j] + (a[i] != i - k),
					dp[i - 1][j - 1] + (a[i] != 0)
				});
			}
		}
	}
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= n; j++) {
			if  (dp[i][j] >= 1e9) cout << "inf" << "\t";
			else cout << dp[i][j] << "\t";
		}
		cout << endl;
	}
	return 0;
}
/*
3
0 0 0
*/
