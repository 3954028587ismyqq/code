#include <iostream>
#include <algorithm>
using namespace std;

const int N = 15;


int a[N][N];
int dp[N][N];
int main() {
	int n, x, y, w;
	cin >> n;
	while (cin >> x >> y >> w) {
		if (x == 0) {
			break;
		}
		a[x][y] = w;
	}
	for (int step = 2; step < 2 * n; step++) {
		int l, r;
		l = max(1, step - n);
		r = min(n, step);
		for (int i = r; i >= l; i--) {
			for (int p = r; p >= i + 1; p--) {
				int v = max({
					dp[i][p], 
					dp[i][p - 1],
					dp[i - 1][p],
					dp[i - 1][p - 1]
				});
				dp[i][p] = v + a[i][step - i] + a[p][step - p];
			}
		}
	}
	cout << dp[n - 1][n] + a[n][n] + a[1][1] << endl;
	return 0;
}
