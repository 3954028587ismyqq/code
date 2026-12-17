#include <iostream>
using namespace std;


long long n;
string s;
long long a[55][55];
long long dp[55][55];
int main() {
	while (cin >> n) {
		if (n == -1) {
			break;
		}
		for (long long i = 1; i <= n; i++) {
			cin >> s;
			s = " " + s;
			for (long long j = 1; j <= n; j++) {
				a[i][j] = s[j] - '0';
				dp[i][j] = 0;
			}
		}
		dp[1][1] = 1;
		for (long long i = 1; i <= n; i++) {
			for (long long j = 1; j <= n; j++) {
				for (long long c = 1; c <= 10; c++) {
//					printf("a[%d][%d] = %d\ta[%d][%d] = %d\n", i - c, j, a[i - c][j], i, j - c, a[i][j - c]);
					if (i - c > 0 && a[i - c][j] == c) {
						dp[i][j] += dp[i - c][j];
					}
					if (j - c > 0 && a[i][j - c] == c) {
						dp[i][j] += dp[i][j - c];
					}
				}
			}
		}
		cout << dp[n][n] << endl;
	}
	return 0;
}
/*
3
121
110
230
*/
