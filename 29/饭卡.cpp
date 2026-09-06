#include <iostream>
#include <algorithm>
using namespace std;


int n, m, v;
int a[1005];
int dp[1005][1005];
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
	}
	cin >> m;
	sort(a + 1, a + n + 1);
	if (m < 5) {
		cout << m << endl;
		return 0;
	}
	v = m - 5;
	for (int i = 1; i < n; i++) {
		for (int j = 0; j <= v; j++) {
			if (j >= a[i]) {
				dp[i][j] = max(dp[i - 1][j], dp[i - 1][j - a[i]] + a[i]);
			} else {
				dp[i][j] = dp[i - 1][j];
			}
		}
	}
	cout << m - a[n] - dp[n - 1][v] << endl;
	return 0;
}
