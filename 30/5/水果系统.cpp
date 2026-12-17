#include <cstring>
#include <iostream>
#include <algorithm>
using namespace std;


int t, n, cnt;
int a[200];
int dp[25010];
int main() {
	cin >> t;
	while (t--) {
		cin >> n;
		for (int i = 1; i <= n; i++) {
			cin >> a[i];
		}
		memset(dp, -0xf, sizeof(dp));
		dp[0] = 0;
		for (int i = 1; i <= n; i++) {
			for (int j = a[i]; j <= 25000; j++) {
				dp[j] = max(dp[j], dp[j - a[i]] + 1);
			}
		}
		cnt = 0;
		for (int i = 1; i <= n; i++) {
			if (dp[a[i]] == 1) {
				cnt++;
			}
		}
		cout << cnt << endl;
	}
	return 0;
}
