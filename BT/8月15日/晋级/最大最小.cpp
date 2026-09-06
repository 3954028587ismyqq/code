#include <iostream>
using namespace std;

const long long INF = 0x3fffffff;


long long m, n;
string s;
long long dp[1005][55]; // 前i个字符余数为j时最少乘号数
long long dp2[1005][55]; // 前i个字符余数为j时最少乘号数
int main() {
	cin >> s >> m;
	n = s.size();
	long long x1 = INF, x2 = -1;
	long long k1 = INF, k2 = INF;

	for (long long i = 0; i <= n; i++) {
		for (long long j = 0; j < m; j++) {
			dp[i][j] = INF;
			dp2[i][j] = 0;
		}
	}

	long long fst = s[0] - '0';
	dp[1][fst % m] = 0;
	dp2[1][fst % m] = 0;

	for (long long i = 2; i <= n; i++) {
		long long tmp = 0;
		for (long long j = 0; j < i; j++) {
			tmp = tmp * 10 + (s[j] - '0');
			if (tmp >= m) tmp %= m;

			for (long long r = 0; r < m; r++) {
				if (dp[j][r] != INF) {
					long long l = (r * tmp) % m;
					long long k = dp[j][r] + (j != 0 ? 1 : 0);
					if (k < dp[i][l]) {
						dp[i][l] = k;
					}
					if (l > dp2[i][l] || (l == dp2[i][l] && k > dp2[i][l]))  {
						dp2[i][l] = k;
					}
				}
			}
		}
	}

	for (long long r = 0; r < m; r++) {
		if (dp[n][r] != INF) {
			if (r < x1) {
				x1 = r;
				k1 = dp[n][r];
			} else if (r == x1 && dp[n][r] < k1) {
				k1 = dp[n][r];
			}
		}
		if (dp2[n][r] != -1) {
			if (r > x2) {
				x2 = r;
				k2 = dp2[n][r];
			} else if (r == x2 && dp2[n][r] < k2) {
				k2 = dp2[n][r];
			}
		}
	}
	cout << x1 << " " << k1 << " " << x2 << " " << k2 << endl;
	return 0;
}

