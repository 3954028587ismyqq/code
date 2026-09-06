#include <iostream>
using namespace std;


int n, x;
int v[1010], w[1010];
long long dp[i][500005];
int main() {
	long long sum = 0;
	cin >> n >> x;
	int top = 0;
	int tot = 0;
	for (int i = 0; i < n; i++) {
		int a, b, c;
		cin >> a >> b >> c;
		int d = a - b;
		if (d >= b) {
			x += d - b;
			sum += c;
		} else {
			v[top] = b - d;
			w[top] = c;
			top++;
		}
	}
	n = top;
	for (int i = 0; i <= x; ++i) dp[i][i] = sum;
	long long ans = sum;
	for (int i = 0; i < n; i++) {
		for (int j = x; j >= v[i]; j--) {
			dp[i][j] = max(dp[i - 1][j], dp[j - v[i]] + w[i]);
		}
	}
	for (int j = 0; j <= x; j++) {
		ans = max(ans, dp[i][j]);
	}
	cout << ans << endl;
	return 0;
}

