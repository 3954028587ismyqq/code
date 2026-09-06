#include <unordered_map>
#include <algorithm>
#include <iostream>
#include <vector>
#include <cmath>
using namespace std;


long long n;
long long dp[100010][20];
long long f(long long l, long long r) {
	if (l > r) return 1;
	long long k = log2(r - l + 1);
	return __gcd(dp[l][k], dp[r - (1 << k) + 1][k]);
}
int main() {
	cin >> n;
	for (long long i = 1; i <= n; i++) {
		cin >> dp[i][0];
	}
	for (long long j = 1; (1 << j) <= n; j++) {
		for (long long i = 1; i + (1 << j) - 1 <= n; i++) {
			dp[i][j] = __gcd(dp[i][j - 1], dp[i + (1 << (j - 1))][j - 1]);
		}
	}
	long long ans = 0;
	for (long long i = 1; i <= n; i++) {
		ans = max(ans, __gcd(f(1, i - 1), f(i + 1, n)));
	}
	cout << ans << endl;
	return 0;
}
