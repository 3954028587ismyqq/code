#include <iostream>
using namespace std;


int a, b, val, m;
int n = 0, c, tmp = 0, ans = 0;
int dp[100005], w[100005], v[100005];
int main() {
	cin >> m >> c;
	for (int i = 1; i <= m; i++) {
		cin >> a >> b >> val;
		if (2 * b - a <= 0) {
			c += a - 2 * b;
			tmp += val;
		} else {
			w[++n] = 2 * b - a;
			v[n] = val;
		}
	}
	for (int i = 1; i <= n; i++) {
		for (int j = c; j >= w[i]; j--) {
			dp[j] = max(dp[j], dp[j - w[i]] + v[i]);
		}
	}
	cout << dp[c] + tmp << endl;
	return 0;
}
