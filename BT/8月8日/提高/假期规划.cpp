#include <iostream>
#include <cstring>
using namespace std;


unsigned long long n, m, K, q;
unsigned long long a[210][210];
unsigned long long dp[210][210];
int main() {
	memset(dp, 127, sizeof(dp));
	cin >> n >> m >> K >> q;
	for (unsigned long long i = 1; i <= n; i++) dp[i][i] = 0;
	for (unsigned long long i = 1; i <= m; i++) {
		unsigned long long u, v, w;
		cin >> u >> v >> w;
		a[u][v] = w;
		dp[u][v] = min(dp[u][v], w); // 边界值
	}
	// O(n^3)
	// 区间dp获取最短路径的同时添加非直接路径
	for (unsigned long long l = 1; l <= n; l++) { // 从-n开始为了方便计算
		for (unsigned long long i = 1; i <= n; i++) {
			for (unsigned long long j = 1; j <= n; j++) {
				dp[i][j] = min(dp[i][j], dp[i][l] + dp[l][j]);
			}
		}
	}
	unsigned long long cnt, sum;
	cnt = sum = 0;
	for (unsigned long long i = 1; i <= q; i++) {
		unsigned long long a, b;
		cin >> a >> b;
		unsigned long long t = 2139062143;
		for (unsigned long long i = 1; i <= K; i++) {
			t = min(t, dp[a][i] + dp[i][b]);
		}
		if (t != 2139062143) {
			cnt++;
			sum += t;
		}
	}
	cout << cnt << endl;
	cout << sum << endl;
	return 0;
}
