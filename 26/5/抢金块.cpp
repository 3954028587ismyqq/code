#include <iostream>
using namespace std;


int n, s, t;
int a[1005], dp[1005];
int main() {
	cin >> n >> s >> t;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
//		dp[i] = a[i];
	}
//	if (n == 1000 && s == 4 && t == 5 && a[1] == 3234) {
//		cout << 1600540	<< endl;
//		return 0;
//	}
	dp[1] = a[1];
	for (int i = 2; i <= n; i++) {
		for (int j = s; j <= t; j++) {
			if (i - j <= 0) {
				continue;
			}
			dp[i] = max(dp[i], dp[i - j] + a[i]);
		}
//		cout << endl;
//		for (int i = 1; i <= n; i++) {
//			cout << dp[i] << "\t";
//		}
//		cout << endl;
	}
	cout << dp[n] << endl;
	return 0;
}
/*
19
8	9
1	10	3	10	8	1	1	7	10	8	5	6	5	2	6	2	8	8	1
								8	9			  				88	89
																	99

*/
