#include <iostream>
using namespace std;


long long x, y, z;
long long n, m;
long long w[32010][3], v[32010][3], dp[32010];
int main() {
	cin >> m >> n;
	for (long long i = 1; i <= n; i++) {
		cin >> x >> y >> z;
		if (z == 0) w[i][0] = x, v[i][0] = x * y;
		else {
			if (w[z][1] == 0) {
				w[z][1] = x;
				v[z][1] = x * y;
			} else {
				w[z][2] = x;
				v[z][2] = x * y;
			}
		}
	}

	for (long long i = 1; i <= n; i++)
		for (long long j = m; j >= 1; j--) {
			if (j >= w[i][0]) {
				dp[j] = max(dp[j], dp[j - w[i][0]] + v[i][0]);
			}
			if (j >= w[i][0] + w[i][1]) {
				dp[j] = max(dp[j], dp[j - w[i][0] - w[i][1]] + v[i][0] + v[i][1]);
			}
			if (j >= w[i][0] + w[i][2])  {
				dp[j] = max(dp[j], dp[j - w[i][0] - w[i][2]] + v[i][0] + v[i][2]);
			}
			if (j >= w[i][0] + w[i][1] + w[i][2]) {
				dp[j] = max(dp[j], dp[j - w[i][0] - w[i][1] - w[i][2]] + v[i][0] + v[i][1] + v[i][2]);
			}
		}
	cout << dp[m] << endl;
	return 0;
}
