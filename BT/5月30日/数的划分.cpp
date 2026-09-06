#include <iostream>
#include <cstring>
using namespace std;


int t, n;
int dp[2000];
int main() {
	cin >> t;
	while (t--) {
		memset(dp, 0, sizeof(dp));
		cin >> n;
		dp[0] = 1;
		for (int i = 1; i <= n; i++) {
			for (int j = i; j <= n; j++) {
				dp[j] = (dp[j] + dp[j - i]) % int(1e9 + 9);
			}
		}
		cout << dp[n] << endl;
	}
	return 0;
}
