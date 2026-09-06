#include <iostream>
#include <algorithm>
using namespace std;


int t, n;
int dp[150][550];
struct p{
	int s, e, w;
} a[550];
bool cmp(p x, p y) {
	return (x.s != y.s ? x.s < y.s : x.e < y.e);
}
int main() {
	cin >> t >> n;
	for (int i = 1; i <= n; i++) {
		cin >> a[i].s >> a[i].e >> a[i].w;
	}
	sort(a + 1, a + n + 1, cmp);
	int ans = 0;
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= n; j++) {
			if (i == j) continue;
			dp[i][j] = a[i].w + a[j].w;
			for (int k = 1; k < i; k++) {
				if (a[k].e < a[j].s) dp[i][j] = max(dp[i][j], dp[k][i] + a[j].w);
				if (a[k].e < a[i].s) dp[i][j] = max({dp[i][j], dp[j][k] + a[i].w, dp[k][j] + a[i].w});
			}
			ans = max(ans, dp[i][j]);
		}
	}
	cout << ans << endl;
	return 0;
}
