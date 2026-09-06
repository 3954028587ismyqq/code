#include <iostream>
using namespace std;


int n, m;
int a[1010];
int dp[1010][1010];
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
		m += a[i];
	}
	m >>= 1;
	dp[0][0] = 1;
	for (int i = 1; i <= n; i++) {
		for (int j = m; j >= 0; j--) {
			for (int k = m; k >= 0; k--) {
				if (j >= a[i]) dp[j][k] |= dp[j - a[i]][k];
				if (k >= a[i]) dp[j][k] |= dp[j][k - a[i]];
			}
		}
	}
	for (int i = m; i >= 1; i--) {
		if (dp[i][i]) {
			cout << i << endl;
			return 0;
		}
	}
	cout << "Impossible\n";
	return 0;
}
