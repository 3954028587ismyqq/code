#include <iostream>
#include <unordered_map>
using namespace std;


int n, m;
int w[300];
unordered_map<int, bool> dp[2];
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		cin >> w[i];
		w[i + n] = -w[i];
	}
	n *= 2;
	dp[0][0] = true;
	for (int i = 1; i <= n; i++) {
		if (w[i] > 0) m += w[i];
		for (int j = 0; j <= m; j++) {
			dp[i % 2][j] |= dp[(i - 1) % 2][j];
			if (j - w[i] >= 0) dp[i % 2][j] |= dp[(i - 1) % 2][j - w[i]];
		}
	}
	int ans = 0;
	for (int i = 1; i <= m; i++) {
		ans += dp[n % 2][i];
	}
	cout << ans << endl;
	return 0;
}
