#include <iostream>
using namespace std;


int n;
int a[1000005], dp[1000005];
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
		dp[i] = 1e9;
	}
	dp[n + 1] = 1e9;
	for (int i = 1; i <= n + 1; i++) {
		dp[i] = min(min(dp[i - 1], dp[i - 2]), dp[i - 3]) + a[i];
//		for (int i = 1; i <= n + 1; i++) {
//			cout << dp[i] << " ";
//		}
//		cout << endl;
	}
	cout << dp[n + 1] << endl;
	return 0;
}

