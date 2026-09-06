#include <iostream>
#include <cstring>
using namespace std;


int n, k;
pair<int, int> a[600];
int dp[600][600];
inline int f(pair<int, int>& a, pair<int, int>& b) {
	int x1, x2, y1, y2;
	x1 = a.first, y1 = a.second;
	x2 = b.first, y2 = b.second;
	return abs(x1 - x2) + abs(y1 - y2);
}
inline int f(int i, int j) {
	return f(a[i], a[j]);
}
int main() {
	cin >> n >> k;
	for (int i = 1; i <= n; i++) {
		cin >> a[i].first >> a[i].second;
	}
	for (int i = 1; i <= n; i++) {
		for (int j = 0; j <= k; j++) {
			dp[i][j] = 10000000; // 初始化为最大值
		}
	}
	dp[1][0] = 0; // 从起点出发，距离0
	for (int i = 2; i <= n; i++) {
		dp[i][0] = dp[i - 1][0] + f(a[i - 1], a[i]); // 预处理
	}
	for (int i = 2; i <= n; i++) { // 每一个节点
		for (int j = 0; j <= min(i, k); j++) { // 跳过的数量
			int minn = max(0, i - j - 1); // 从哪个点开始
			for (int p = minn; p < i; p++) { // 遍历
				int step = i - p - 1; // 计算跳过了几个
				if (j >= step && dp[i][j - step] != 10000000) { // 如果有值
					// 前p个点跳过j - step个点的最小距离 + 从p点到i点的距离
					dp[i][j] = min(dp[i][j], dp[p][j - step] + f(a[p], a[i])); // 状态转移方程
				}
			}
		}
	}
	cout << dp[n][k] << endl;
	return 0;
}
