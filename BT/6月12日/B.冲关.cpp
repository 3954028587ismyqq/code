#include <algorithm>
#include <iostream>
using namespace std;

const int64_t inf = 0x3fffffff;


int64_t n, m;
int64_t e[110];
int64_t v[20010];
int64_t dp[20010];
int main() {
	cin >> n >> m;
	fill_n(&dp[1], n, -inf);
	for (int i = 1; i <= m; i++) cin >> e[i];
	for (int i = 1; i <= n; i++) cin >> v[i];
	dp[1] = v[1];
	for (int i = 1; i <= n - 1; i++) {
		if (dp[i] == -inf) continue;
		for (int j = 1; j <= m; j++) {
			int k = i + e[j];
			if (k <= n) dp[k] = max(dp[k], dp[i] + v[k]);
			else dp[n] = max(dp[n], dp[i]);
		}
	}
//	for (int i = 1; i <= n; i++) cout << dp[i] << ' ';
//	cout << endl;
	cout << dp[n] << endl;
	return 0;
}
/*
7 1
7
11 34 46 91 85 24 74
ÕýÈ·:11
*/
