#include <iostream>
using namespace std;


int m, n;
int s[10010], t[10010], dp[10010];
int main() {
	cin >> m >> n;
	for (int i = 1; i <= n; i++) {
		cin >> s[i] >> t[i];
	}
	for (int i = 1; i <= n; i++) {
		for (int j = m; j >= 0; j--) {
			for (int k = 0; k <= j / t[i]; k++) {
				dp[j] = max(dp[j], dp[j - k * t[i]] + k * s[i]);
			}
		}
	}
	cout << dp[m] << endl;
	return 0;
}
