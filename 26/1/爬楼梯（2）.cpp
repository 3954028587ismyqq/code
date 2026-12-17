#include <iostream>
using namespace std;


long long n;
long long dp[1005];
int main() {
	cin >> n;
	dp[1] = 1;
	dp[2] = 1;
	for (int i = 3; i <= n; i++) {
		dp[i] = (dp[i - 1] + dp[i - 2]) % 100007;
	}
//	for (int i = 1; i <= n; i++) {
//		cout << dp[i] << " ";
//	}
//	cout << endl;
	cout << dp[n] << endl;
	return 0;
}
/*

1 2 3 4 5 6 7 8 9 10
1 1

 */
