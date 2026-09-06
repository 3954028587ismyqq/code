#include <iostream>
#include <cstring>
using namespace std;


int n, maxn, minn;
int a[500], sum[500];
int min_dp[500][500], max_dp[500][500];
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
		a[i + n] = a[i];
	}
	for (int i = 1; i <= 2 * n; i++) {
		sum[i] = sum[i - 1] + a[i];
	}
	memset(min_dp, 0x3f, sizeof(min_dp));
	memset(max_dp, -0x3f, sizeof(max_dp));
	for (int i = 1; i <= 2 * n; i++) {
		min_dp[i][i] = max_dp[i][i] = 0;
	}
	for (int len = 2; len <= n; len++) {
		for (int l = 1; l + len - 1 <= n * 2; l++) {
			int r = l + len - 1;
			for (int k = l; k < r; k++) {
				int x =sum[r] - sum[l - 1];
				min_dp[l][r] = min(min_dp[l][r], min_dp[l][k] + min_dp[k + 1][r] + x);
				max_dp[l][r] = max(max_dp[l][r], max_dp[l][k] + max_dp[k + 1][r] + x);
			}
		}
	}
	minn = 0x3f3f3f3f;
	maxn = -0x3f3f3f3f;
	for (int i = 1; i <= n; i++) {
		int j = i + n - 1;
		minn = min(minn, min_dp[i][j]);
		maxn = max(maxn, max_dp[i][j]);
	}
	cout << minn << endl << maxn << endl;
	return 0;
}
