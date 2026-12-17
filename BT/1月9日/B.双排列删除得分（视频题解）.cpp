#include <algorithm>
#include <iostream>
using namespace std;


int n;
int a[400010];
int pos[200010];
unsigned long long dp[400010];
unsigned long long sum[400010];
int main() {
	cin >> n;
	for (int i = 1; i <= n * 2; i++) {
		cin >> a[i];
		sum[i] = sum[i - 1] + a[i];
		if (pos[a[i]] == 0) {
			pos[a[i]] = i;
			dp[i] = dp[i - 1];
		} else {
			dp[i] = max(dp[i - 1], dp[pos[a[i]] - 1] + sum[i] - sum[pos[a[i]] - 1]);
		}
	}
	cout << dp[2 * n] << endl;
	return 0;
}
