#include <iostream>
#include <vector>
using namespace std;


int s, ans, u = 0;
int dp[5010][5010];
int a[1010], b[1010];
void dfs(int x) {
	int t, k;
	cin >> t >> k;
	t = t << 1;
	if (k > 0) {
		for (int i = 1; i <= k; i++) {
			cin >> a[i] >> b[i];
		}
		for (int i = 1; i <= k; i++) {
			for (int j = s; j >= t + b[i]; j--) {
				dp[x][j] = max(dp[x][j - b[i]] + a[i], dp[x][j]);
			}
		}
	} else {
		int l = x << 1, r = x << 1 | 1;
		dfs(l);
		dfs(r);
		for (int i = s; i >= t; i--) {
			for (int j = 0; j <= i - t; j++) {
				dp[x][i] = max(dp[x][i], dp[l][j] + dp[r][i - t - j]);
			}
		}
	}
}
int main() {
	cin >> s;
	s--;
	dfs(1);
	cout << dp[1][s] << endl;
	return 0;
}
