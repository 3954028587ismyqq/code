#include <iostream>
using namespace std;


int n, sum = 0, ans = 0x3fffffff;
int a[300];
bool dp[10000][200];
int main() {
	cin >> n;
	dp[0][0] = true;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
		sum += a[i];
		for (int j = 5000; j >= a[i]; j--) {
			for (int k = 100; k >= 1; k--) {
				if (dp[j - a[i]][k - 1]) {
					dp[j][k] = true;
				}
			}
		}
	}
	for (int i = 0; i <= 5000; i++) {
		if (dp[i][n / 2]) {
			ans = min(ans, abs(i * 2 - sum));
		}
	}
	cout << (sum - ans) / 2 << " " << (sum + ans) / 2 << endl;
	return 0;
}
