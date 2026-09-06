#include <cstring>
#include <iostream>
#include <algorithm>
using namespace std;

int n, m;
string fruits;
int dp[1010][1010][2]; // dp[i][j][d] 表示前i个水果，切了j个，当前朝向d（0左1右）的最小体力消耗
const int INF = 0x3f3f3f3f;

int inf;
int main() {
	cin >> n >> m;
	cin >> fruits;
	// 初始化dp为无穷大
	memset(dp, 0x3f, sizeof(dp));
	inf = dp[0][0][0];
	dp[0][0][1] = 0; // 初始朝右，体力0

	for (int i = 1; i <= n; i++) {
		int num = fruits[i - 1] - '0'; // 水果方向，1~4
		int d_req; // 水果要求的水平朝向：1右，0左
		int cost_v; // 垂直方向消耗体力
		if (num == 1 || num == 2) {
			d_req = 1; // 右
		} else {
			d_req = 0; // 左
		}
		if (num % 2 == 1) { // 方向1或3，上
			cost_v = 3;
		} else { // 方向2或4，下
			cost_v = 2;
		}

		for (int j = 0; j <= i; j++) {
			// 不切第i个水果，朝向不变
			dp[i][j][0] = min(dp[i][j][0], dp[i - 1][j][0]);
			dp[i][j][1] = min(dp[i][j][1], dp[i - 1][j][1]);

			// 切第i个水果，要求j >= 1
			if (j > 0) {
				// 情况1：之前朝向与d_req相同，无需转向
				dp[i][j][d_req] = min(dp[i][j][d_req], dp[i - 1][j - 1][d_req] + cost_v);
				// 情况2：之前朝向与d_req相反，需要转向（消耗6）
				dp[i][j][d_req] = min(dp[i][j][d_req], dp[i - 1][j - 1][1 - d_req] + 6 + cost_v);
			}
		}
//		cout << "\033[32";
//		for (int j = 0; j <= n; j++) {
//			if (dp[i][j][0] == inf) {
//				cout << "\033[31minf\033[32m\t";
//			} else {
//				cout << dp[i][j][0] << "\t";
//			}
//		}
//		cout << endl;
//		for (int j = 0; j <= n; j++) {
//			if (dp[i][j][1] == inf) {
//				cout << "\033[31minf\033[32m\t";
//			} else {
//				cout << dp[i][j][1] << "\t";
//			}
//		}
//		cout << "\033[0m" << endl << endl;
	}

	int ans = 0;
	for (int j = 0; j <= n; j++) {
		if (dp[n][j][0] <= m || dp[n][j][1] <= m) {
			ans = j;
		}
	}
	cout << ans << endl;
	return 0;
}
