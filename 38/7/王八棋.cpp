#include <iostream>
#include <algorithm>
using namespace std;


long long n, m, a, b, c, d;
long long v[400], dp[50][50][50][50];
int main() {
	cin >> n >> m;
	for (long long i = 1; i <= n; i++) {
		cin >> v[i];
	}
	for (long long i = 1; i <= m; i++) {
		long long t;
		cin >> t;
		switch (t) {
			case 1:
				a++;
			case 2:
				b++;
			case 3:
				c++;
			case 4:
				d++;
		}
	}
	dp[0][0][0][0] = v[1];
	for (long long i = 0; i <= a; i++) {
		for (long long j = 0; j <= b; j++) {
			for (long long k = 0; k <= c; k++) {
				for (long long l = 0; l <= d; l++) {
					long long t = 1 + i + j * 2 + k * 3 + l * 4;
					if (i >= 1) dp[i][j][k][l] = max(dp[i][j][k][l], dp[i - 1][j][k][l] + v[t]);
					if (j >= 1) dp[i][j][k][l] = max(dp[i][j][k][l], dp[i][j - 1][k][l] + v[t]);
					if (k >= 1) dp[i][j][k][l] = max(dp[i][j][k][l], dp[i][j][k - 1][l] + v[t]);
					if (l >= 1) dp[i][j][k][l] = max(dp[i][j][k][l], dp[i][j][k][l - 1] + v[t]);
				}
			}
		}
	}
	cout << dp[a][b][c][d] << endl;
	return 0;
}
