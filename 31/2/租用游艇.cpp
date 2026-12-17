#include <iostream>
#include <cstring>
using namespace std;


int n, t;
int dp[250][250]; // dp[起点][终点]
int main() {
	cin >> n;
	memset(dp, 0x3ff, sizeof(dp));
	for (int i = 1; i <= n; i++) {
		for (int j = i + 1; j <= n; j++) {
			cin >> dp[i][j];
		}
	}
	for (int d = 3; d <= n; d++) { // 距离
		for (int i = 1; i <= n - d + 1; i++) { // 起点
			int j = i + d - 1; // 终点
			for (int k = i + 1; k < j; k++) { // 中间节点
				dp[i][j] = min(dp[i][j], dp[i][k] + dp[k][j]);
			}
		}
	}
	cout << dp[1][n] << endl; // 从1到n的最小代价
	return 0;
}
