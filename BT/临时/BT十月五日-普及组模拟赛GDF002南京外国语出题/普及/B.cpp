#include <iostream>
#include <algorithm>
using namespace std;


long long a[200010];
long long b[200010];
int dp[200010];
int n, m, k, ans;
int main() {
	cin >> n >> m >> k;
	for (int i = 1; i <= n; i++) cin >> a[i], a[i] += a[i - 1];
	for (int i = 1; i <= m; i++) cin >> b[i], b[i] += b[i - 1];
	for (int i = 0; i <= n; i++) {
		if (a[i] > k) continue;
		int j = upper_bound(b + 1, b + m + 1, k - a[i]) - b - 1;
		ans = max(ans, i + j);
	}
	cout << ans << endl;
	return 0;
}
/*
2 2 4
3 1
2 3
*/
