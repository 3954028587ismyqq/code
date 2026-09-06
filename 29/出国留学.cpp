#include <iostream>
using namespace std;


int n, m, f;
int a[10005];
double ans;
double dp[2][10005], c[10005];
int main () {
	while (cin >> n >> m) {
		if (n == 0 && m == 0) {
			break;
		}
		f = 1;
		for (int i = 1; i <= m; i++) {
			cin >> a[i] >> c[i];
			c[i] = 1.0 - c[i];
		}
		for (int i = 0; i <= n; i++) {
			dp[0][i] = 1;
		}
		for (int i = 1; i <= m; i++) {
			for (int j = 0; j <= n; j++) {
				if (j >= a[i]) {
					dp[f][j] = min(dp[1 - f][j], dp[1 - f][j - a[i]] * c[i]);
				} else {
					dp[f][j] = dp[1 - f][j];
				}
			}
			f = 1 - f;
		}
		ans = (1 - dp[1 - f][n]);
		ans *= 100;
		printf("%.1lf%%\n", ans);
	}
	return 0;
}
