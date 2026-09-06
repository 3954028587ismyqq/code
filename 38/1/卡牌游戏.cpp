#include <iostream>
#include <cstring>
using namespace std;


int n;
int a[150], dp[150][150];
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
	}
	for (int i = 2; i <= n - 1; i++) {
		dp[i][i] = a[i - 1] * a[i] * a[i + 1];
	}
	for (int len = 2; len <= n - 2; len++) {
		for (int x = 2; x + len - 1 <= n; x++) {
			int y = x + len - 1;
			dp[x][y] = min(
				a[x - 1] * a[y + 1] * a[x] + dp[x + 1][y],
				a[x - 1] * a[y + 1] * a[y] + dp[x][y - 1]
			);
			for (int k = x + 1; k < y; k++) {
				dp[x][y] = min(
					dp[x][y], 
					dp[x][k - 1] + dp[k + 1][y] + a[x - 1] * a[y + 1] * a[k]
				);
			}
		}
	}
	cout << dp[2][n - 1] << endl;
	return 0;
}
