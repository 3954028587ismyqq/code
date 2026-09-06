#include <iostream>
using namespace std;


long long n, maxn;
long long a[1000010];
long long dp[1000010];
int main() {
	cin >> n;
	maxn = -0x3fffffff;
	dp[0] = 0;
	for (long long i = 1; i <= n; i++) {
		cin >> a[i];
		// a[i] + a[i - 1]是为了躲避封路
		dp[i] = max(a[i] + a[i - 1], dp[i - 1] + a[i]);
		maxn = max(dp[i], maxn);
	}
	cout << maxn << endl;
	return 0;
}
