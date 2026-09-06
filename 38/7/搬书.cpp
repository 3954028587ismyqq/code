#include <iostream>
#include <algorithm>
using namespace std;


int a[4][150];
int dp[150][150][150];
int main() {
	for (int i = 1; i <= 3; i++) {
		cin >> a[i][0];
	}
	for (int i = 1; i <= 3; i++) {
		for (int j = 1; j <= a[i][0]; j++) {
			cin >> a[i][j];
		}
	}
	for (int i = a[1][0]; i >= 0; i--) {
		for (int j = a[2][0]; j >= 0; j--) {
			for (int k = a[3][0]; k >= 0; k--) {
				int w = (a[1][0] + a[2][0] + a[3][0]) - (i + j + k);
				dp[i][j][k] = max({
					dp[i + 1][j][k] + a[1][i + 1] * w,
					dp[i][j + 1][k] + a[2][j + 1] * w,
					dp[i][j][k + 1] + a[3][k + 1] * w
				});
			}
		}
	}
	cout << dp[0][0][0] << endl;
	return 0;
}
