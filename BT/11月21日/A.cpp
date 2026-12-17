#include <iostream>
using namespace std;


int n, m, x, y;
int a[110][110];
long long dp[110][110];
int main() {
	cin >> n >> m;
	for (int i = 1; i <= n; i++) {
		dp[i][0] = dp[i - 1][1];
		for (int j = 1; j <= m; j++) {
			cin >> a[i][j];
			dp[i][j] = dp[i][j - 1] + a[i][j];
			if (a[i][j] > a[x][y]) {
				x = i, y = j;
			}
		}
	}
	cout << dp[x][y] << endl;
	return 0;
}
