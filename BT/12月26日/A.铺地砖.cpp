#include <iostream>
using namespace std;


unsigned long long n;
unsigned long long dp[100010];
int main() {
	cin >> n;
	dp[1] = 1;
	dp[2] = 3;
	for (unsigned long long i = 3; i <= n; i++) {
		dp[i] = (dp[i - 1] + dp[i - 2] * 2) % 1000000007;
	}
	cout << dp[n] << endl;
	return 0;
}
