#include <iostream>
using namespace std;


long long n;
long long a[100050];
long long dp[100050];
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
	}
	for (int i = 1; i <= n; i++) {
		int j = min(i + a[i], n + 1);
		dp[j] = max(dp[j], dp[i] + 1);
	}
//	for (int i = 1; i <= n; i++) {
//		cout << dp[i] << " ";
//	}
//	cout << "\n\n" << endl;
	cout << dp[n + 1] << endl;
	return 0;
}
/*

1 2 3 4 5 6 7 8 9 10
1 1 

 */
