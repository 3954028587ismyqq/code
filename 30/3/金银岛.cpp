#include <iostream>
#include <cstring>
using namespace std;


int t;
int a[25] {
	0, 1 * 1, 2 * 2, 3 * 3, 4 * 4, 5 * 5,
	6 * 6, 7 * 7, 8 * 8, 9 * 9, 10 * 10,
	11 * 11, 12 * 12, 13 * 13, 14 * 14, 15 * 15,
	16 * 16, 17 * 17, 18 * 18, 19 * 19, 20 * 20
};
int dp[500];
int main() {
	while (cin >> t) {
		if (t == 0) {
			break;
		}
		memset(dp, 0, sizeof(dp));
		dp[0] = 1;
		for (int i = 1; i <= 20; i++) {
			for (int j = a[i]; j <= t; j++) {
				dp[j] += dp[j - a[i]];
			}
		}
		cout << dp[t] << endl;
	}
	return 0;
}
