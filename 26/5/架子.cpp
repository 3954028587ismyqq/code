#include <iostream>
using namespace std;


int c, r, n, x, y;
int a[105],  dp[105];
int main() {
	cin >> c >> r >> n;
	for (int i = 1; i <= n; i++) {
		cin >> x >> y;
		a[x] = max(a[x], y);
	}
	dp[0] = a[1];
	dp[1] = max(a[1], a[2]);
	dp[2] = max(a[1], max(a[2], a[3]));
	for (int i = 3; i <= c; i++) {
		dp[i] = min(dp[i - 3] + max(a[i], max(a[i - 1], a[i + 1])), dp[i - 1] + a[i + 1]);
//		for (int j = 1; j <= c; j++) {
//			cout << dp[j] << " ";
//		}
//		cout << endl;
	}
	cout << dp[c] << endl;
	return 0;
}
