#include <iostream>
using namespace std;


long long n;
long long a[1005], dp[1005];
int main() {
	cin >> n;
	for (long long i = 1; i <= n / 2; i++) {
		for (long long j = 2; i * j <= n; j++) {
			a[i * j] += i;
		}
	}
	for (long long i = 1; i <= n; i++) {
		for (long long j = i; j <= n; j++) {
			dp[j] = max(dp[j], dp[j - i] + a[i]);
		}
	}
	cout << dp[n] << endl;
	return 0;
}
