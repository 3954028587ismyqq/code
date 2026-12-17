#include <algorithm>
#include <iostream>

using namespace std;


int n, k;
long long a[5010]; // 独自一人的拖延时间
long long b[5010]; // 与朋友一起的拖延时间
long long dp[2510][5010]; // 前i对朋友中选j个人能拖的最长时间
int main() {
	cin >> n >> k;
	for (long long i = 1; i <= n; i++) cin >> a[i];
	for (long long i = 1; i <= n; i++) cin >> b[i];
	for (long long i = 1; i <= n / 2; i++) { // 只有n/2对朋友
		for (long long j = 1; j <= k; j++) { // 要的人数
			if (j >= 2) {
				dp[i][j] = max({
					dp[i - 1][j],
					dp[i - 1][j - 1] + a[i],
					dp[i - 1][j - 1] + a[i + n / 2],
					dp[i - 1][j - 2] + b[i] + b[i + n / 2]
				});
			} else {
				dp[i][j] = max({
					dp[i - 1][j],
					dp[i - 1][j - 1] + a[i],
					dp[i - 1][j - 1] + a[i + n / 2],
				});
			}
//			cout << dp[i][j] << "\t";
		}
//		cout << "\n";
	}
	cout << dp[n / 2][k] << endl;
	return 0;
}
